/**
 * Project:  Senni
 * File:     kern_print.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include <ng/types.hpp>
#include <ng/vararg.hpp>

namespace ng { namespace kern {

    /**
     * @brief Put character
     *
     * @param c Character
     */
    void Kputc(char c);

    /**
     * @brief Varargs formatted print
     *
     * @param fmt Format string
     * @param args Arguments
     */
    void Kvprintf(const char *fmt, va_list args);

    /**
     * @brief Formatted print
     *
     * @param fmt Format string
     * @param ... Arguments
     */
    void Kprintf(const char *fmt, ...);

    /**
     * @brief Formatted print to buffer
     *
     * @param buf Buffer
     * @param len Buffer length
     * @param fmt Format string
     * @param ... Arguments
     * @return s32 Number of bytes written
     */
    s32 Ksnprintf(char *buf, size_t len, const char *fmt, ...);

}} // namespace ng::kern
