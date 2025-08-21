/**
 * Project:  Senni
 * File:     kern_pagetable.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "../kern_addr.hpp"
#include "../kern_pageblock.hpp"
#include "../kern_print.hpp"
#include <ng/assert.hpp>
#include <ng/result.hpp>
#include <ng/types.hpp>
#include <ng/util.hpp>

namespace ng { namespace kern {

    constexpr u64 PTE_PRESENT       = 1ULL;
    constexpr u64 PTE_RW            = 1ULL << 1;
    constexpr u64 PTE_USER          = 1ULL << 2;
    constexpr u64 PTE_WRITE_THROUGH = 1ULL << 3;
    constexpr u64 PTE_CACHE_DISABLE = 1ULL << 4;
    constexpr u64 PTE_ACCESSED      = 1ULL << 5;
    constexpr u64 PTE_DIRTY         = 1ULL << 6;
    constexpr u64 PTE_HUGE          = 1ULL << 7;
    constexpr u64 PTE_GLOBAL        = 1ULL << 8;
    constexpr u64 PTE_NX            = 1ULL << 63;

    /**
     * @brief Page table level
     *
     */
    enum class TableLevel : uint8_t { PML4 = 0, PDPT = 1, PD = 2, PT = 3 };

    template <TableLevel Level>
    struct NextLevelT {
        static_assert(Level != TableLevel::PT);
        static constexpr TableLevel value = static_cast<TableLevel>((static_cast<uint8_t>(Level) + 1));
    };

    template <TableLevel Level>
    constexpr TableLevel NextLevel = NextLevelT<Level>::value;

    /**
     * @brief Page table entry
     *
     */
    union PageTableEntry {
        u64 All;
        struct {
            u64 Present      : 1;
            u64 Rw           : 1;
            u64 User         : 1;
            u64 WriteThrough : 1;
            u64 CacheDisable : 1;
            u64 Accessed     : 1;
            u64 Dirty        : 1;
            u64 Huge         : 1;
            u64 Global       : 1;
            u64 Reserved     : 3;
            u64 PageFrame    : 40;
        };

        /**
         * @brief Initialize null PTE
         *
         */
        constexpr PageTableEntry() : All(0) {}

        /**
         * @brief Set entry
         *
         * @param pa Physical address
         * @param flags Flags
         */
        void Set(PhysAddr pa, u64 flags) {
            NG_DEBUG_ASSERT_NONZERO(pa);
            NG_KERN_DEBUG_ASSERT_PAGE_ALIGNED(pa);
            All = flags | pa.AsUptr();
        }

        /**
         * @brief Clear entry
         *
         */
        void Clear() { All = 0; }

        /**
         * @brief Get the physical address of the page frame this PTE points to. On debug builds, check the page frame is non-zero
         *
         * @return PhysAddr
         */
        PhysAddr GetPageFrame() const {
            NG_DEBUG_ASSERT_NONZERO(PageFrame);
            return PageFrame << 12;
        }

        void Show() const {
            Kprintf("=== PageTableEntry (addr=0x%p) ===\n", this);

            char buf[NG_FORMAT_FLAGS_BUF_SIZE];

            NG_FORMAT_FLAGS(buf, All,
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

            Kprintf("Raw:       0x%llx\n", All);
            Kprintf("Flags:     %s\n", buf);
            Kprintf("PageFrame: 0x%p\n", GetPageFrame());
        }
    };

    /**
     * @brief Page table
     *
     */
    template <TableLevel Level>
    class PageTableBody {
      public:
        PageTableBody() {}
        ~PageTableBody() {}

        /**
         * @brief Allocate a new page table
         *
         * @return Result<PageTable<Level> *>
         */
        static Result<PageTableBody<Level> *> Allocate();

        /**
         * @brief Recursively finalize the page table
         *
         */
        void FinalizeRecursive();

        /**
         * @brief Get a pointer to the first page table entry
         *
         * @return Pte*
         */
        PageTableEntry *GetFirstEntry() { return m_entries; }

        /**
         * @brief Map physical memory to a virtual address
         *
         * @param va Virtual address
         * @param pa Physical address
         * @param flags Flags
         * @return Status
         */
        Status Map(VirtAddr va, PhysAddr pa, u64 flags);

        /**
         * @brief Unmap a virtual address
         *
         * @param va Virtual address
         * @return Status
         */
        Status Unmap(VirtAddr va);

        /**
         * @brief Translate a virtual address using the page table
         *
         * @param va Virtual address
         * @return PhysAddr Physical address
         */
        Result<PhysAddr> Translate(VirtAddr va) const;

        /**
         * @brief Check if the page table is empty
         *
         * @return true
         * @return false
         */
        bool IsEmpty() const;

        void Show() const {
            Kprintf("=== PageTableBody (addr=0x%p) ===\n", this);
            for (u32 i = 0; i < 512; ++i) {
                m_entries[i].Show();
            }
        }

      private:
        PageTableEntry m_entries[512];

        NG_NOCOPY_NOMOVE(PageTableBody)
    };

    using PageTableBodyPML4 = PageTableBody<TableLevel::PML4>;
    using PageTableBodyPDPT = PageTableBody<TableLevel::PDPT>;
    using PageTableBodyPD   = PageTableBody<TableLevel::PD>;
    using PageTableBodyPT   = PageTableBody<TableLevel::PT>;

    /**
     * @brief Page table
     *
     */
    class PageTable {
      public:
        explicit PageTable(PageTableBodyPML4 *pml4) : m_pml4(pml4) {}
        ~PageTable() { FinalizeRecursive(); }

        PageTable(PageTable &&other) : m_pml4(other.m_pml4) { other.m_pml4 = nullptr; }
        PageTable &operator=(PageTable &&other) {
            m_pml4       = other.m_pml4;
            other.m_pml4 = nullptr;
            return *this;
        }

        /**
         * @brief Create a new page table
         *
         * @return Result<PageTable>
         */
        static Result<PageTable> Create() {
            auto     *pml4 = NG_RESULT_GET_OR_RETURN(PageTableBodyPML4::Allocate());
            PageTable table(pml4);
            return table;
        }

        /**
         * @brief Recursively finalize the page table
         *
         */
        void FinalizeRecursive() {
            if (m_pml4 != nullptr) {
                m_pml4->FinalizeRecursive();
                m_pml4 = nullptr;
            }
        }

        /**
         * @brief Map physical memory to a virtual address
         *
         * @param va Virtual address
         * @param pa Physical address
         * @param flags Flags
         * @return Status
         */
        Status Map(VirtAddr va, PhysAddr pa, u64 flags);

        /**
         * @brief Map a block of pages
         *
         * @param va Virtual address
         * @param pages Page block
         * @param flags Flags
         * @return Status
         */
        Status MapPages(VirtAddr va, PageBlock pages, u64 flags);

        /**
         * @brief Unmap a virtual address
         *
         * @param va Virtual address
         * @return Status
         */
        Status Unmap(VirtAddr va);

        /**
         * @brief Translate a virtual address using the page table
         *
         * @param va Virtual address
         * @return PhysAddr Physical address
         */
        Result<PhysAddr> Translate(VirtAddr va) const;

        /**
         * @brief Get the Page Map Level 4
         *
         * @return PageTableBodyPML4*
         */
        PageTableBodyPML4 *GetPML4() { return m_pml4; }

        /**
         * @brief Load the page table
         *
         */
        void Load() const;

        /**
         * @brief Setup default mapping
         *
         */
        void SetupDefaultMapping();

      private:
        PageTableBodyPML4 *m_pml4 = nullptr;

        /**
         * @brief Map kernel
         *
         */
        void MapKernel();

        /**
         * @brief Setup higher-half identity mapping
         *
         */
        void MapIdentity();

        NG_NOCOPY(PageTable)
    };

}} // namespace ng::kern
