/**
 * Project:  Senni
 * File:     math.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/traits.hpp>
#include <ng/types.hpp>

namespace ng { namespace math {

    /**
     * @brief Return minimum of two numeric value
     *
     * @tparam T
     * @param a
     * @param b
     * @return T
     */
    template <typename T>
    constexpr T Min(T a, T b) {
        return a < b ? a : b;
    }

    /**
     * @brief Return maximum of two numeric value
     *
     * @tparam T
     * @param a
     * @param b
     * @return T
     */
    template <typename T>
    constexpr T Max(T a, T b) {
        return a > b ? a : b;
    }

    /**
     * @brief Clamp numeric value between min and max
     *
     * @tparam T
     * @param value
     * @param min
     * @param max
     * @return T
     */
    template <typename T>
    constexpr T Clamp(T value, T min, T max) {
        return min(max(value, min), max);
    }

    /**
     * @brief Align value up
     *
     * @tparam T1
     * @tparam T2
     * @param value
     * @param alignment
     * @return T
     */
    template <typename T1, typename T2>
    constexpr auto AlignUp(T1 value, T2 alignment) {
        return (value + alignment - 1) & ~(alignment - 1);
    }

    /**
     * @brief Align value down
     *
     * @tparam T1
     * @tparam T2
     * @param value
     * @param alignment
     * @return T
     */
    template <typename T1, typename T2>
    constexpr auto AlignDown(T1 value, T2 alignment) {
        return value & ~(alignment - 1);
    }

    /**
     * @brief Ceil division
     *
     * @tparam T1
     * @tparam T2
     * @param a
     * @param b
     * @return constexpr auto
     */
    template <typename T1, typename T2>
    constexpr auto CeilDiv(T1 a, T2 b) {
        return (a + b - 1) / b;
    }

    /**
     * @brief Check if value is aligned
     *
     * @tparam T1
     * @tparam T2
     * @param value
     * @param alignment
     * @return true
     * @return false
     */
    template <typename T1, typename T2>
    constexpr bool IsAligned(T1 value, T2 alignment) {
        return (value & (alignment - 1)) == 0;
    }

    namespace detail {
        template <typename T>
        constexpr T ByteEqualMask() {
            T mask = 0;
            for (size_t i = 0; i < sizeof(T); ++i) {
                mask |= static_cast<T>(0x01) << (i * 8);
            }
            return mask;
        }
    } // namespace detail

    /**
     * @brief Check if all bytes of value are same
     *
     * @tparam T Integer
     * @param value Value
     * @return true All bytes are same
     * @return false Not all bytes are same
     */
    template <typename T>
    bool AllBytesSame(T value) {
        if constexpr (is_same_v<T, u8>) {
            return true;
        }
        u8 b   = static_cast<u8>(value);
        T  rep = b * detail::ByteEqualMask<T>();
        return value == rep;
    }

}} // namespace ng::math
