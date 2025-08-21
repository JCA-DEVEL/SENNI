/**
 * Project:  Senni
 * File:     util.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/types.hpp>

/* -------------------------------------------------------------------------- */

extern "C" size_t strlen(const char *s);                          // fwdecl
extern "C" char  *strncat(char *dest, const char *src, size_t n); // fwdecl

/* -------------------------------------------------------------------------- */

#define NG_DETAIL_STRINGIZE2(x) #x
#define NG_DETAIL_CONCAT2(a, b) a##b

/* -------------------------------------------------------------------------- */

/**
 * @brief Stringizes a token
 *
 */
#define NG_STRINGIZE(x) NG_DETAIL_STRINGIZE2(x)

/**
 * @brief Concatenates two tokens
 *
 */
#define NG_CONCAT(a, b) NG_DETAIL_CONCAT2(a, b)

/**
 * @brief Declares a class as not copyable
 *
 */
#define NG_NOCOPY(class)                                                                                                                             \
  private:                                                                                                                                           \
    class(const class &)            = delete;                                                                                                        \
    class &operator=(const class &) = delete;

/**
 * @brief Declares a class as not movable
 *
 */
#define NG_NOMOVE(class)                                                                                                                             \
  private:                                                                                                                                           \
    class(class &&)            = delete;                                                                                                             \
    class &operator=(class &&) = delete;

/**
 * @brief Declares a class as not copyable or movable
 *
 */
#define NG_NOCOPY_NOMOVE(class)                                                                                                                      \
  private:                                                                                                                                           \
    class(const class &)            = delete;                                                                                                        \
    class &operator=(const class &) = delete;                                                                                                        \
    class(class &&)                 = delete;                                                                                                        \
    class &operator=(class &&)      = delete;

/**
 * @brief Void expression
 *
 */
#define NG_UNUSED(x) (void)(x)

/**
 * @brief Define a switch case for converting an enum to a string
 *
 */
#define NG_ENUMSTRING(e)                                                                                                                             \
    case e:                                                                                                                                          \
        return #e;
/**
 * @brief Define a default switch case for converting an enum to a string
 *
 */
#define NG_ENUMSTRING_DEFAULT                                                                                                                        \
    default:                                                                                                                                         \
        return "Unknown";

/**
 * @brief Format bitflags into a string
 *
 */
#define NG_FORMAT_FLAGS(buf, flags, ...)                                                                                                             \
    do {                                                                                                                                             \
        bool   _first    = true;                                                                                                                     \
        char  *_buf      = (buf);                                                                                                                    \
        size_t _buf_size = sizeof(buf);                                                                                                              \
        auto   _flags    = (flags);                                                                                                                  \
        (_buf)[0]        = '\0';                                                                                                                     \
        __VA_ARGS__                                                                                                                                  \
        if (_first) {                                                                                                                                \
            size_t _len = ::strlen(_buf);                                                                                                            \
            if (_buf_size > _len + 1) {                                                                                                              \
                ::strncat(_buf, "None", _buf_size - _len - 1);                                                                                       \
            }                                                                                                                                        \
        }                                                                                                                                            \
    } while (0)

/**
 * @brief For use in NG_FORMAT_FLAGS
 *
 */
#define NG_FORMAT_FLAG(flag)                                                                                                                         \
    if ((_flags) & (flag)) {                                                                                                                         \
        if (!_first) {                                                                                                                               \
            size_t _len = ::strlen(_buf);                                                                                                            \
            if (_buf_size > _len + 3) {                                                                                                              \
                ::strncat(_buf, " | ", _buf_size - _len - 1);                                                                                        \
            }                                                                                                                                        \
        }                                                                                                                                            \
        size_t _len = ::strlen(_buf);                                                                                                                \
        if (_buf_size > _len + ::strlen(#flag)) {                                                                                                    \
            ::strncat(_buf, #flag, _buf_size - _len - 1);                                                                                            \
        }                                                                                                                                            \
        _first = false;                                                                                                                              \
    }

#define NG_FORMAT_FLAGS_BUF_SIZE 0x100

/**
 * @brief Number of items in an array
 *
 */
#define NG_NUM_ITEMS(x) (sizeof(x) / sizeof((x)[0]))

/* Run code only in debug builds */
#ifdef NG_DEBUG_BUILD
#define NG_IF_DEBUG(...) __VA_ARGS__
#else
#define NG_IF_DEBUG(...)
#endif

/**
 * @brief Mark code as unreachable
 *
 */
#ifdef NG_DEBUG_BUILD
#define NG_UNREACHABLE __builtin_unreachable
#endif
