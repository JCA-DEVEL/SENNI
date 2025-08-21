/**
 * Project:  Senni
 * File:     kern_bitmap.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/optional.hpp>
#include <ng/result.hpp>
#include <ng/span.hpp>
#include <ng/types.hpp>
#include <ng/util.hpp>

namespace ng { namespace kern {

    /**
     * @brief Bit array
     *
     */
    class Bitmap {
      public:
        Bitmap();
        /**
         * @brief Construct a new bit array
         *
         * @param data Storage
         * @param initialValue Initialize all bits to this value
         */
        Bitmap(Span<u8> data, bool initialValue);
        ~Bitmap();

        /**
         * @brief Set a bit in the bit array
         *
         * @param bit Bit index
         */
        void Set(u64 bit);

        /**
         * @brief Clear a bit in the bit array
         *
         * @param bit Bit index
         */
        void Clear(u64 bit);

        /**
         * @brief Check if a bit is set
         *
         * @param bit Bit index
         * @return true
         * @return false
         */
        bool IsSet(u64 bit) const;

        /**
         * @brief Clear a range of bits
         *
         * @param start Starting bit index
         * @param count Number of bits to clear
         */
        void ClearMany(u64 start, u64 count);

        /**
         * @brief Set a range of bits
         *
         * @param start Starting bit index
         * @param count Number of bits to set
         */
        void SetMany(u64 start, u64 count);

        /**
         * @brief Find a clear bit
         *
         * @return Optional<u64> Bit index, or empty if not found
         */
        Optional<u64> FindClear() const;

        /**
         * @brief Fill the bit array
         *
         * @param value Value
         */
        void Fill(bool value);

      private:
        Span<u8> m_data;
        size_t   m_searchStartBit;
    };

}} // namespace ng::kern
