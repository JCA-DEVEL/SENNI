/**
 * Project:  Senni
 * File:     kern_pageallocator.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "kern_addr.hpp"
#include "kern_bitmap.hpp"
#include "kern_pageblock.hpp"
#include <ng/optional.hpp>
#include <ng/result.hpp>

namespace ng { namespace kern {

    /**
     * @brief Page frame allocator
     *
     */
    class PageAllocator {
      public:
        explicit PageAllocator();
        ~PageAllocator();

        /**
         * @brief Initialize page frame allocator
         *
         */
        void Initialize();

        /**
         * @brief Allocate a page.
         *
         * @return Result<PhysAddr> Physical address of allocated page
         */
        Result<PhysAddr> AllocatePage();

        /**
         * @brief Free a page.
         *
         * @param addr Physical address of page
         */
        void FreePage(PhysAddr addr);

        /**
         * @brief Get index of page from physical address
         *
         * @param addr Physical address of page
         * @return u64 Page index
         */
        u64 GetPageIndexFromPhysAddr(PhysAddr addr) const;

        /**
         * @brief Get physical address of page from index
         *
         * @param index Page index
         * @return PhysAddr Physical address of page
         */
        PhysAddr GetPhysicalAddrFromPageIndex(u64 index) const;

      private:
        /**
         * @brief Find a page block that can be used for the bitmap
         *
         * @param bitmapSizeBytes Size of bitmap in bytes
         * @return PageBlock Page block
         */
        PageBlock FindBitmapPages(size_t bitmapSizeBytes) const;

        /**
         * @brief Initialize the page bitmap
         *
         */
        void InitializeBitmap();

        bool          m_initialized;
        PhysAddrRange m_usableRange;
        size_t        m_pageCount;
        Bitmap        m_bitmap;
    };

}} // namespace ng::kern
