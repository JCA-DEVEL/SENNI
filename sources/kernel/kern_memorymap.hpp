/**
 * Project:  Senni
 * File:     kern_memorymap.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "kern_addr.hpp"
#include <ng/span.hpp>
#include <ng/types.hpp>

namespace ng { namespace kern {

    /**
     * @brief Entry of memory map
     *
     */
    class MemoryMapEntry : public PhysAddrRange {
      public:
        enum class Type : u8 {
            /**
             * @brief Unknown
             *
             */
            Unknown,
            /**
             * @brief Memory is usable
             *
             */
            Usable,
            /**
             * @brief Memory is reserved for kernel
             *
             */
            Kernel,
            /**
             * @brief Memory is reserved for framebuffer
             *
             */
            Framebuffer,
            /**
             * @brief Memory is reserved for bootloader
             *
             */
            Bootloader,
            /**
             * @brief Memory is reserved
             *
             */
            Reserved,
        };

        MemoryMapEntry(PhysAddrRange range, Type type) : PhysAddrRange(range), m_type(type) {}

        /**
         * @brief Get type of entry
         *
         * @return Type
         */
        Type GetType() const { return m_type; }

      private:
        Type m_type;
    };

    /**
     * @brief Memory map
     *
     */
    class MemoryMap : public Span<MemoryMapEntry> {
      public:
        MemoryMap() : Span(nullptr, 0) {}
        /**
         * @brief Construct a new Memory Map object
         *
         * @param pEntries
         * @param noEntries
         */
        MemoryMap(MemoryMapEntry *pEntries, size_t noEntries) : Span(pEntries, noEntries) {}

        /**
         * @brief Get total usable memory in bytes
         *
         * @return size_t
         */
        size_t TotalUsableMemory() const;
    };

    /**
     * @brief Get the memory map
     *
     * @return MemoryMap&
     */
    MemoryMap &GetMemoryMap();

}} // namespace ng::kern
