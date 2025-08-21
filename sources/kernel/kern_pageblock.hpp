/**
 * Project:  Senni
 * File:     kern_pageblock.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "kern_addr.hpp"
#include <ng/assert.hpp>

namespace ng { namespace kern {

    /**
     * @brief Block of physical page frames
     *
     */
    class PageBlock {
      public:
        /**
         * @brief Construct a new page block
         *
         * @param start Physical address of the first page
         * @param numPages Nonzero number of pages
         */
        PageBlock(PhysAddr start, size_t numPages) : m_start(start), m_numPages(numPages) {
            NG_KERN_ASSERT_PAGE_ALIGNED(start);
            NG_ASSERT_NONZERO(numPages);
        }

        /**
         * @brief Physical address of the first page
         *
         * @return PhysAddr
         */
        PhysAddr Start() const { return m_start; }
        /**
         * @brief Number of pages in the block
         *
         * @return size_t
         */
        size_t NumPages() const { return m_numPages; }

      private:
        PhysAddr m_start;
        size_t   m_numPages;
    };

}} // namespace ng::kern
