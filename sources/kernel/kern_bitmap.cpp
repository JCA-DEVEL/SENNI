/**
 * Project:  Senni
 * File:     kern_bitmap.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_bitmap.hpp"
#include <ng/math.hpp>
#include <ng/memory.hpp>
#include <ng/optional.hpp>
#include <ng/span.hpp>

namespace ng { namespace kern {

    Bitmap::Bitmap() : m_searchStartBit(0) {}

    Bitmap::Bitmap(Span<u8> data, bool initialValue) : m_data(data), m_searchStartBit(0) { Fill(initialValue); }

    Bitmap::~Bitmap() {}

    void Bitmap::Set(u64 bit) {
        u64 index = bit / 8;
        NG_ASSERTF(index < m_data.NumItems(), "out of bounds");

        u8 mask = 1 << (bit % 8);
        m_data[index] |= mask;
    }

    void Bitmap::Clear(u64 bit) {
        u64 index = bit / 8;
        NG_ASSERTF(index < m_data.NumItems(), "out of bounds");

        u8 mask = ~(1 << (bit % 8));
        m_data[index] &= mask;

        if (bit < m_searchStartBit) {
            m_searchStartBit = bit;
        }
    }

    bool Bitmap::IsSet(u64 bit) const {
        u64 index = bit / 8;
        NG_ASSERTF(index < m_data.NumItems(), "out of bounds");

        u8 mask = 1 << (bit % 8);
        return (m_data[index] & mask) != 0;
    }

    void Bitmap::ClearMany(u64 start, u64 count) {
        if (count == 0) {
            return;
        }

        NG_ASSERTF(start <= ~0ULL - count, "overflow");
        u64 end = start + count;

        u64 startByte = start / 8;
        u64 endByte   = math::CeilDiv(end, 8);
        NG_ASSERTF(endByte <= m_data.NumItems(), "out of bounds");

        u64 startBit = start % 8;
        u64 endBit   = end % 8;

        {
            u8 *byte     = &m_data[startByte];
            u64 bitStart = startBit;
            u64 bitEnd   = (startByte == endByte - 1 && endBit != 0) ? endBit : 8;
            for (u64 bit = bitStart; bit < bitEnd; ++bit) {
                u64 bitIndex = (startByte * 8) + bit;
                if (bitIndex >= end)
                    break;
                *byte &= ~(1 << bit);
            }
        }

        if ((endByte - 1) > startByte && endBit != 0) {
            u8 *byte = &m_data[endByte - 1];
            for (u64 bit = 0; bit < endBit; ++bit) {
                u64 bitIndex = ((endByte - 1) * 8) + bit;
                if (bitIndex < start)
                    continue;
                *byte &= ~(1 << bit);
            }
        }

        u64 fullStart = (startBit == 0) ? startByte : startByte + 1;
        u64 fullEnd   = (endBit == 0) ? endByte : endByte - 1;

        if (fullStart < fullEnd && fullEnd <= m_data.NumItems()) {
            memset(&m_data[fullStart], 0, fullEnd - fullStart);
        }

        if (start < m_searchStartBit) {
            m_searchStartBit = start;
        }
    }

    void Bitmap::SetMany(u64 start, u64 count) {
        if (count == 0) {
            return;
        }

        NG_ASSERTF(start <= ~0ULL - count, "overflow");
        u64 end = start + count;

        u64 startByte = start / 8;
        u64 endByte   = math::CeilDiv(end, 8);
        NG_ASSERTF(endByte <= m_data.NumItems(), "out of bounds");

        u64 startBit = start % 8;
        u64 endBit   = end % 8;

        {
            u8 *byte     = &m_data[startByte];
            u64 bitStart = startBit;
            u64 bitEnd   = (startByte == endByte - 1 && endBit != 0) ? endBit : 8;
            for (u64 bit = bitStart; bit < bitEnd; ++bit) {
                u64 bitIndex = (startByte * 8) + bit;
                if (bitIndex >= end)
                    break;
                *byte |= 1 << bit;
            }
        }

        if ((endByte - 1) > startByte && endBit != 0) {
            u8 *byte = &m_data[endByte - 1];
            for (u64 bit = 0; bit < endBit; ++bit) {
                u64 bitIndex = ((endByte - 1) * 8) + bit;
                if (bitIndex < start)
                    continue;
                *byte |= 1 << bit;
            }
        }

        u64 fullStart = (startBit == 0) ? startByte : startByte + 1;
        u64 fullEnd   = (endBit == 0) ? endByte : endByte - 1;

        if (fullStart < fullEnd && fullEnd <= m_data.NumItems()) {
            memset(&m_data[fullStart], 0xFF, fullEnd - fullStart);
        }
    }

    Optional<u64> Bitmap::FindClear() const {
        u64 bitIndex = m_searchStartBit;
        while (bitIndex < m_data.NumItems() * 8) {
            u64 byteIndex = bitIndex / 8;
            u8  byte      = m_data[byteIndex];
            if (byte == 0xFF) {
                bitIndex = (byteIndex + 1) * 8;
                continue;
            }
            for (u64 bit = bitIndex % 8; bit < 8; ++bit, ++bitIndex) {
                if ((byte & (1 << bit)) == 0) {
                    return bitIndex;
                }
            }
            bitIndex = (byteIndex + 1) * 8;
        }
        return Optional<u64>::Empty();
    }

    void Bitmap::Fill(bool value) {
        m_data.Fill(value ? 0xFF : 0);
        m_searchStartBit = value ? m_data.NumItems() * 8 : 0;
    }

}} // namespace ng::kern
