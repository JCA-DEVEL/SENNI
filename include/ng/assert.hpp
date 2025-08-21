/**
 * Project:  Senni
 * File:     assert.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/math.hpp>
#include <ng/traits.hpp>
#include <ng/types.hpp>
#include <ng/util.hpp>

#ifdef NG_KERNEL
// fwdecl
namespace ng { namespace kern {
    void Panic [[noreturn]] (const char *file, u32 line, const char *func, const char *fmt, ...);
}} // namespace ng::kern

#define NG_PANIC_FUNC ::ng::kern::Panic
#else
#error "only support kernel"
#endif

/**
 * @brief Panic with formatted message
 *
 */
#define NG_PANIC(...) NG_PANIC_FUNC(__FILE_NAME__, __LINE__, __FUNCTION__, __VA_ARGS__)

/**
 * @brief Assert expr is true. If not, panic with formatted message
 *
 */
#define NG_ASSERTF(expr, ...)                                                                                                                        \
    do {                                                                                                                                             \
        if (!(expr)) {                                                                                                                               \
            NG_PANIC(__VA_ARGS__);                                                                                                                   \
        }                                                                                                                                            \
    } while (0)
#define NG_DEBUG_ASSERTF(...) NG_IF_DEBUG(NG_ASSERTF(__VA_ARGS__))

/**
 * @brief Assert with default message
 *
 */
#define NG_ASSERT(expr)      NG_ASSERTF(expr, "assertion failed: %s", #expr);
#define NG_DEBUG_ASSERT(...) NG_IF_DEBUG(NG_ASSERT(__VA_ARGS__))

/*
 * In all integer comparison assertion, we assert lhs and rhs are the same type,
 * to avoid e.g. comparing physical-tagged address with virtual-tagged address.
 */

/**
 * @brief Assert lhs and rhs are the same type
 *
 */
#define NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs) static_assert(::ng::is_same_v<decltype(lhs), decltype(rhs)>)

/**
 * @brief Assert (u64) lhs == (u64) rhs
 *
 */
#define NG_ASSERT_EQUAL(lhs, rhs)                                                                                                                    \
    do {                                                                                                                                             \
        NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs);                                                                                                    \
        u64 _lhs_val = static_cast<u64>(lhs);                                                                                                        \
        u64 _rhs_val = static_cast<u64>(rhs);                                                                                                        \
        NG_ASSERTF(_lhs_val == _rhs_val, "assertion failed: %s (=0x%0llX) == %s (=0x%0llX)", #lhs, _lhs_val, #rhs, _rhs_val);                        \
    } while (0)
#define NG_DEBUG_ASSERT_EQUAL(...) NG_IF_DEBUG(NG_ASSERT_EQUAL(__VA_ARGS__))

/**
 * @brief Assert (u64) lhs != (u64) rhs
 *
 */
#define NG_ASSERT_NOT_EQUAL(lhs, rhs)                                                                                                                \
    do {                                                                                                                                             \
        NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs);                                                                                                    \
        u64 _lhs_val = static_cast<u64>(lhs);                                                                                                        \
        u64 _rhs_val = static_cast<u64>(rhs);                                                                                                        \
        NG_ASSERTF(_lhs_val != _rhs_val, "assertion failed: %s (=0x%0llX) != %s (=0x%0llX)", #lhs, _lhs_val, #rhs, _rhs_val);                        \
    } while (0)
#define NG_DEBUG_ASSERT_NOT_EQUAL(...) NG_IF_DEBUG(NG_ASSERT_NOT_EQUAL(__VA_ARGS__))

/**
 * @brief Assert (u64) lhs < (u64) rhs
 *
 */
#define NG_ASSERT_LT(lhs, rhs)                                                                                                                       \
    do {                                                                                                                                             \
        NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs);                                                                                                    \
        u64 _lhs_val = static_cast<u64>(lhs);                                                                                                        \
        u64 _rhs_val = static_cast<u64>(rhs);                                                                                                        \
        NG_ASSERTF(_lhs_val < _rhs_val, "assertion failed: %s (=0x%0llX) < %s (=0x%0llX)", #lhs, _lhs_val, #rhs, _rhs_val);                          \
    } while (0)
#define NG_DEBUG_ASSERT_LT(...) NG_IF_DEBUG(NG_ASSERT_LT(__VA_ARGS__))

/**
 * @brief Assert (u64) lhs <= (u64) rhs
 *
 */
#define NG_ASSERT_LTE(lhs, rhs)                                                                                                                      \
    do {                                                                                                                                             \
        NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs);                                                                                                    \
        u64 _lhs_val = static_cast<u64>(lhs);                                                                                                        \
        u64 _rhs_val = static_cast<u64>(rhs);                                                                                                        \
        NG_ASSERTF(_lhs_val <= _rhs_val, "assertion failed: %s (=0x%0llX) <= %s (=0x%0llX)", #lhs, _lhs_val, #rhs, _rhs_val);                        \
    } while (0)
#define NG_DEBUG_ASSERT_LTE(...) NG_IF_DEBUG(NG_ASSERT_LTE(__VA_ARGS__))

/**
 * @brief Assert (u64) lhs > (u64) rhs
 *
 */
#define NG_ASSERT_GT(lhs, rhs)                                                                                                                       \
    do {                                                                                                                                             \
        NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs);                                                                                                    \
        u64 _lhs_val = static_cast<u64>(lhs);                                                                                                        \
        u64 _rhs_val = static_cast<u64>(rhs);                                                                                                        \
        NG_ASSERTF(_lhs_val > _rhs_val, "assertion failed: %s (=0x%0llX) > %s (=0x%0llX)", #lhs, _lhs_val, #rhs, _rhs_val);                          \
    } while (0)
#define NG_DEBUG_ASSERT_GT(...) NG_IF_DEBUG(NG_ASSERT_GT(__VA_ARGS__))

/**
 * @brief Assert (u64) lhs >= (u64) rhs
 *
 */
#define NG_ASSERT_GTE(lhs, rhs)                                                                                                                      \
    do {                                                                                                                                             \
        NG_DETAIL_INTEGER_ASSERT_GUARD(lhs, rhs);                                                                                                    \
        u64 _lhs_val = static_cast<u64>(lhs);                                                                                                        \
        u64 _rhs_val = static_cast<u64>(rhs);                                                                                                        \
        NG_ASSERTF(_lhs_val >= _rhs_val, "assertion failed: %s (=0x%0llX) >= %s (=0x%0llX)", #lhs, _lhs_val, #rhs, _rhs_val);                        \
    } while (0)
#define NG_DEBUG_ASSERT_GTE(...) NG_IF_DEBUG(NG_ASSERT_GTE(__VA_ARGS__))

/**
 * @brief Assert val != 0
 *
 */
#define NG_ASSERT_NONZERO(val)       NG_ASSERTF((val) != 0, "assertion failed: %s != 0", #val);
#define NG_DEBUG_ASSERT_NONZERO(...) NG_IF_DEBUG(NG_ASSERT_NONZERO(__VA_ARGS__))

/**
 * @brief Assert val == false
 *
 */
#define NG_ASSERT_FALSE(val)       NG_ASSERTF((val) == false, "assertion failed: %s == false", #val);
#define NG_DEBUG_ASSERT_FALSE(...) NG_IF_DEBUG(NG_ASSERT_FALSE(__VA_ARGS__))

/**
 * @brief Assert ptr != nullptr
 *
 */
#define NG_ASSERT_NOT_NULL(ptr)       NG_ASSERTF((ptr) != nullptr, "assertion failed: %s != nullptr", #ptr);
#define NG_DEBUG_ASSERT_NOT_NULL(...) NG_IF_DEBUG(NG_ASSERT_NOT_NULL(__VA_ARGS__))

/**
 * @brief Assert ptr is aligned to alignment
 *
 */
#define NG_ASSERT_ALIGNED(ptr, alignment)                                                                                                            \
    do {                                                                                                                                             \
        uptr _ptr_val   = static_cast<uptr>(ptr);                                                                                                    \
        uptr _align_val = static_cast<uptr>(alignment);                                                                                              \
        NG_ASSERTF(::ng::math::IsAligned(_ptr_val, _align_val), "%s (=0x%llX) is not aligned to %s (=0x%llX)", #ptr, _ptr_val, #alignment,           \
                   _align_val);                                                                                                                      \
    } while (0)
#define NG_DEBUG_ASSERT_ALIGNED(...) NG_IF_DEBUG(NG_ASSERT_ALIGNED(__VA_ARGS__))
