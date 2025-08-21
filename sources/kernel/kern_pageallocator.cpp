/**
 * Project:  Senni
 * File:     kern_pageallocator.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_pageallocator.hpp"
#include "kern_addr.hpp"
#include "kern_bitmap.hpp"
#include "kern_constants.hpp"
#include "kern_debug.hpp"
#include "kern_memorymap.hpp"
#include "kern_pageblock.hpp"
#include "kern_print.hpp"
#include <ng/assert.hpp>
#include <ng/math.hpp>
#include <ng/optional.hpp>
#include <ng/result.hpp>

namespace ng { namespace kern {

    namespace {
        constexpr u32 DEBUG_NO_MAXALLOC = -1;
    } // namespace

    PageAllocator::PageAllocator() : m_initialized(false), m_pageCount(0) {}

    PageAllocator::~PageAllocator() {}

    void PageAllocator::Initialize() {
        NG_ASSERT_FALSE(m_initialized);

        InitializeBitmap();
        m_initialized = true;

        NG_KERN_LOG("initialized (usable = %zu KBytes)", GetMemoryMap().TotalUsableMemory() >> 10);
    }

    Result<PhysAddr> PageAllocator::AllocatePage() {
        NG_ASSERT(m_initialized);

        static u32 noAllocs = 0;
        if (noAllocs++ == DEBUG_NO_MAXALLOC) {
            return Status::OutOfMemory();
        }

        Optional<u64> option = m_bitmap.FindClear();
        if (option.IsEmpty()) {
            return Status::OutOfMemory();
        }
        u64 index = option.GetUnchecked();

        m_bitmap.Set(index);
        // NG_KERN_LOG("allocate page index=%zu, phys=0x%p", index, GetPhysicalAddrFromPageIndex(index));

        return GetPhysicalAddrFromPageIndex(index);
    }

    void PageAllocator::FreePage(PhysAddr addr) {
        NG_ASSERT(m_initialized);

        u64 index = GetPageIndexFromPhysAddr(addr);
        NG_ASSERTF(m_bitmap.IsSet(index), "double free of page index=%zu, phys=0x%p", index, addr);

        m_bitmap.Clear(index);
        // NG_KERN_LOG("free page index=%zu, phys=0x%p", index, addr);
    }

    PageBlock PageAllocator::FindBitmapPages(size_t bitmapSizeBytes) const {
        size_t numPagesNeeded = math::CeilDiv(bitmapSizeBytes, NG_KERN_PAGE_SIZE);

        for (auto &entry : GetMemoryMap()) {
            if (entry.GetType() == MemoryMapEntry::Type::Usable && entry.Size() >= numPagesNeeded * NG_KERN_PAGE_SIZE) {
                return PageBlock(entry.Start(), numPagesNeeded);
            }
        }

        NG_KERN_PANIC("could not find usable memory for bitmap");
    }

    u64 PageAllocator::GetPageIndexFromPhysAddr(PhysAddr addr) const {
        NG_ASSERT(m_usableRange.Contains(addr));
        NG_KERN_ASSERT_PAGE_ALIGNED(addr);

        u64 index = (addr - m_usableRange.Start()) / NG_KERN_PAGE_SIZE;
        return index;
    }

    PhysAddr PageAllocator::GetPhysicalAddrFromPageIndex(u64 index) const {
        NG_ASSERT_LT(index, m_pageCount);

        return m_usableRange.Start() + (index * NG_KERN_PAGE_SIZE);
    }

    void PageAllocator::InitializeBitmap() {
        MemoryMap &memoryMap = GetMemoryMap();

        for (auto &entry : memoryMap) {
            if (entry.GetType() == MemoryMapEntry::Type::Usable) {
                m_usableRange = m_usableRange.Union(entry);
            }
        }
        NG_ASSERTF(m_usableRange.HasValue(), "no usable memory");

        m_pageCount = m_usableRange.NumPagesFloor();

        size_t    bitmapSize  = math::CeilDiv(m_pageCount, 8);
        PageBlock bitmapPages = FindBitmapPages(bitmapSize);

        bool initialValue = true; // Initially, all pages are marked as used.
        m_bitmap          = Bitmap(Span<u8>(bitmapPages.Start().AsVirtual(), bitmapSize), initialValue);

        // Mark usable memory as free
        for (auto &entry : memoryMap) {
            if (entry.GetType() == MemoryMapEntry::Type::Usable) {
                m_bitmap.ClearMany(GetPageIndexFromPhysAddr(entry.Start()), entry.NumPagesFloor());
            }
        }

        // Mark the bitmap itself as used
        m_bitmap.SetMany(GetPageIndexFromPhysAddr(bitmapPages.Start()), bitmapPages.NumPages());
    }

}} // namespace ng::kern
