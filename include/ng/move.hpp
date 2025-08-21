/**
 * Project:  Senni
 * File:     move.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/traits.hpp>
#include <ng/types.hpp>

namespace ng {

    template <typename T>
    constexpr remove_reference_t<T> move(T &&value) {
        return static_cast<remove_reference_t<T>>(value);
    }

    template <typename T>
    constexpr remove_reference_t<T> forward(T &&value) {
        return static_cast<remove_reference_t<T>>(value);
    }

    template <typename T>
    constexpr T &&forward(T &value) {
        return static_cast<T &&>(value);
    }

} // namespace ng

inline void *operator new(size_t, void *addr) { return addr; }
inline void *operator new[](size_t, void *addr) { return addr; }
