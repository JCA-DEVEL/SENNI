/**
 * Project:  Senni
 * File:     kern_pagetable.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_pagetable.hpp"
#include "../kern_debug.hpp"
#include "../kern_kernel.hpp"
#include "../kern_limine.hpp"
#include "../kern_memorymap.hpp"
#include "kern_cpu.hpp"
#include <ng/assert.hpp>
#include <ng/math.hpp>
#include <ng/result.hpp>
#include <ng/types.hpp>
#include <ng/util.hpp>

namespace ng { namespace kern {

    namespace {
        /*
         * "Combined Page-Directory and Page-Table Protection"
         * Ref:https://megalodon.jp/ref/2025-0815-0531-47/https://i.sstatic.net:443/zAk3W.png
         */
        constexpr u64 INTERMEDIATE_PAGE_TABLE_FLAGS = PTE_PRESENT | PTE_RW;

        constexpr u64 KERNEL_PTE_FLAGS = PTE_PRESENT | PTE_RW;

        constexpr uptr GetLevelShift(TableLevel level) { return 12 + ((3 - static_cast<int>(level)) * 9); }

        template <TableLevel Level>
        inline uptr GetEntryIndex(VirtAddr va) {
            return (va.AsUptr() >> GetLevelShift(Level)) & 0x1FF;
        }
    } // namespace

    template <TableLevel Level>
    Result<PageTableBody<Level> *> PageTableBody<Level>::Allocate() {
        PageAllocator &pageAllocator = Kernel::GetPageAllocator();
        PhysAddr       tablePhys     = NG_RESULT_GET_OR_RETURN(pageAllocator.AllocatePage());

        AddrRange(tablePhys, NG_KERN_PAGE_SIZE).ZeroFill();

        return tablePhys.AsPtr<PageTableBody<Level>>();
    }

    template <TableLevel Level>
    void PageTableBody<Level>::FinalizeRecursive() {
        NG_KERN_LOG("FinalizeRecursive (addr=0x%p, level=%d)", this, Level);
        PageAllocator &pageAllocator = Kernel::GetPageAllocator();

        for (auto &entry : m_entries) {
            if (entry.Present) {
                if constexpr (Level != TableLevel::PT) {
                    using NextTable = PageTableBody<NextLevel<Level>>;

                    NG_DEBUG_ASSERT_NOT_NULL(entry.GetPageFrame());
                    NextTable *child = entry.GetPageFrame().AsPtr<NextTable>();

                    child->FinalizeRecursive();
                }
                entry.Clear();
            }
        }

        pageAllocator.FreePage(VirtAddr(this).AsPhysical());
    }

    template <TableLevel Level>
    bool PageTableBody<Level>::IsEmpty() const {
        for (const auto &entry : m_entries) {
            if (entry.Present) {
                return false;
            }
        }
        return true;
    }

    template <TableLevel Level>
    Result<PhysAddr> PageTableBody<Level>::Translate(VirtAddr va) const {
        uptr                  index = GetEntryIndex<Level>(va);
        const PageTableEntry &entry = m_entries[index];

        if (!entry.Present) {
            NG_KERN_WARN("not mapped (va=0x%p, level=%d)", va, Level);
            return Status::NotFound();
        }

        if constexpr (Level == TableLevel::PT) {
            PhysAddr pa = entry.GetPageFrame() | (va.AsUptr() & (NG_KERN_PAGE_SIZE - 1));
            return pa;
        } else {
            using NextTable = PageTableBody<NextLevel<Level>>;

            NextTable *table = entry.GetPageFrame().AsPtr<NextTable>();
            return table->Translate(va);
        }
    }

    template <TableLevel Level>
    Status PageTableBody<Level>::Map(VirtAddr va, PhysAddr pa, u64 flags) {
        NG_DEBUG_ASSERT_NONZERO(pa);
        NG_ASSERT(flags & PTE_PRESENT);

        uptr            index = GetEntryIndex<Level>(va);
        PageTableEntry &entry = m_entries[index];

        if constexpr (Level == TableLevel::PT) {
            if (entry.Present) {
                NG_KERN_WARN("already mapped (va=0x%p, level=%d)", va, Level);
                return Status::InvalidArgument();
            }

            entry.Set(pa, flags);
        } else {
            using NextTable = PageTableBody<NextLevel<Level>>;

            NextTable *nextTable;
            bool       finalizeOnFailure = false;

            if (entry.Present) {
                nextTable = entry.GetPageFrame().AsPtr<NextTable>();
            } else {
                nextTable         = NG_RESULT_GET_OR_RETURN(NextTable::Allocate());
                finalizeOnFailure = true;
            }

            entry.Set(VirtAddr(nextTable).AsPhysical(), INTERMEDIATE_PAGE_TABLE_FLAGS);

            Status status = nextTable->Map(va, pa, flags);
            if (status.IsFailure()) {
                NG_KERN_WARN("map is failure: %s (0x%08x)", status.GetMessage(), status.GetCode());

                if (finalizeOnFailure) {
                    nextTable->FinalizeRecursive();
                }

                return status;
            }
        }

        return Status::Success();
    }

    template <TableLevel Level>
    Status PageTableBody<Level>::Unmap(VirtAddr va) {
        NG_KERN_LOG("unmap level=%d va=0x%llx", Level, va);

        uptr            index = GetEntryIndex<Level>(va);
        PageTableEntry &entry = m_entries[index];

        if (!entry.Present) {
            NG_KERN_WARN("not mapped");
            return Status::InvalidState(); // not mapped
        }

        if constexpr (Level == TableLevel::PT) {
            entry.Clear();

            cpu::Invlpg(va);
        } else {
            using NextTable = PageTableBody<NextLevel<Level>>;

            NextTable *nextTable = entry.GetPageFrame().AsPtr<NextTable>();

            Status status = nextTable->Unmap(va);
            if (status.IsFailure()) {
                NG_KERN_WARN("unmap is failure: %s (0x%08x)", status.GetMessage(), status.GetCode());
                return status;
            }

            if (nextTable->IsEmpty()) {
                nextTable->FinalizeRecursive();
            }
        }

        return Status::Success();
    }

    void PageTable::Load() const {
        PhysAddr addr = VirtAddr(m_pml4).AsPhysical();
        cpu::reg::cr3::Write(addr);
        NG_KERN_LOG("load page table (cr3=0x%llx)", addr);
    }

    namespace {
        /**
         * @brief Get if memory map entry should be mapped
         *
         * @param entry Entry
         * @return true Map this entry
         * @return false Do not map
         */
        bool ShouldIdentityMap(const MemoryMapEntry &entry) {
            switch (entry.GetType()) {
            case MemoryMapEntry::Type::Usable:
            case MemoryMapEntry::Type::Kernel:
            case MemoryMapEntry::Type::Framebuffer:
            case MemoryMapEntry::Type::Bootloader:
                return true;
            default:
                return false;
            }
        }

        /**
         * @brief Get flags for mapping a memory map entry
         *
         * @param entry Entry
         * @return u64 Flags
         */
        u64 GetIdentityMapFlags(const MemoryMapEntry &entry) {
            NG_UNUSED(entry);
            return PTE_PRESENT | PTE_RW;
        }
    } // namespace

    void PageTable::MapKernel() {
        VirtAddr kernelVirt    = VirtAddr(KERNEL_START);
        VirtAddr kernelVirtEnd = VirtAddr(KERNEL_END);
        size_t   numPages      = math::CeilDiv(kernelVirtEnd - kernelVirt, NG_KERN_PAGE_SIZE) + 1; // TODO: fix equation

        PhysAddr  kernelPhys = limine::GetKernelPhysBase();
        PageBlock pages(kernelPhys, numPages);

        u64 flags = KERNEL_PTE_FLAGS;

        // NG_KERN_LOG("kernel start=0x%llx, end=0x%llx, pages=%zu", kernelVirt, kernelVirtEnd, numPages);

        NG_STATUS_ASSERT(MapPages(kernelVirt, pages, flags));
    }

    void PageTable::MapIdentity() {
        for (const auto &entry : GetMemoryMap()) {
            if (!ShouldIdentityMap(entry)) {
                continue;
            }

            u64       flags = GetIdentityMapFlags(entry);
            PageBlock pages(entry.Start(), entry.NumPagesFloor());

            NG_STATUS_ASSERT(MapPages(entry.Start().AsVirtual(), pages, flags));
        }
    }

    void PageTable::SetupDefaultMapping() {
        MapKernel();
        MapIdentity();
    }

    Status PageTable::Map(VirtAddr va, PhysAddr pa, u64 flags) { return m_pml4->Map(va, pa, flags); }

    Result<PhysAddr> PageTable::Translate(VirtAddr va) const { return m_pml4->Translate(va); }

    Status PageTable::MapPages(VirtAddr va, PageBlock pages, u64 flags) {
        char desc[NG_FORMAT_FLAGS_BUF_SIZE];

        NG_FORMAT_FLAGS(desc, flags,
                        NG_FORMAT_FLAG(PTE_PRESENT)       //
                        NG_FORMAT_FLAG(PTE_RW)            //
                        NG_FORMAT_FLAG(PTE_USER)          //
                        NG_FORMAT_FLAG(PTE_WRITE_THROUGH) //
                        NG_FORMAT_FLAG(PTE_CACHE_DISABLE) //
                        NG_FORMAT_FLAG(PTE_ACCESSED)      //
                        NG_FORMAT_FLAG(PTE_DIRTY)         //
                        NG_FORMAT_FLAG(PTE_HUGE)          //
                        NG_FORMAT_FLAG(PTE_GLOBAL)        //
                        NG_FORMAT_FLAG(PTE_NX));

        // NG_KERN_LOG("[MapPages] va=0x%016llx, pa=0x%016llx, flags=%s, pages=%zu", va, pages.Start(), desc, pages.NumPages());

        for (size_t i = 0; i < pages.NumPages(); ++i) {
            uptr   offset = i * NG_KERN_PAGE_SIZE;
            Status status = Map(va + offset, pages.Start() + offset, flags);

            if (status.IsFailure()) {
                NG_KERN_WARN("[MapPages] failure: %s (0x%08x), i=%zu", status.GetMessage(), status.GetCode(), i);

                for (size_t j = i; j-- > 0;) {
                    uptr offset = j * NG_KERN_PAGE_SIZE;
                    NG_STATUS_ASSERT(Unmap(va + offset));
                }

                return status;
            }
        }

        return Status::Success();
    }

    Status PageTable::Unmap(VirtAddr va) { return m_pml4->Unmap(va); }

    template class PageTableBody<TableLevel::PML4>;
    template class PageTableBody<TableLevel::PDPT>;
    template class PageTableBody<TableLevel::PD>;
    template class PageTableBody<TableLevel::PT>;

}} // namespace ng::kern
