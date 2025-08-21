/**
 * Project:  Senni
 * File:     kern_constants.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/types.hpp>

namespace ng { namespace kern {

    namespace detail {
        // NOLINTBEGIN(bugprone-reserved-identifier)
        extern "C" u8 __kernel_start[];
        extern "C" u8 __kernel_end[];

        extern "C" u8 __kernel_stack_start[];
        extern "C" u8 __kernel_stack_end[];
        // NOLINTEND(bugprone-reserved-identifier)}
    } // namespace detail

    inline constexpr u8 *KERNEL_START = detail::__kernel_start;
    inline constexpr u8 *KERNEL_END   = detail::__kernel_end;

    inline constexpr u8 *KERNEL_STACK_START = detail::__kernel_stack_start;
    inline constexpr u8 *KERNEL_STACK_END   = detail::__kernel_stack_end;

}} // namespace ng::kern

/**
 * @brief
 *
 */
#define NG_KERN_PAGE_SIZE 0x1000
