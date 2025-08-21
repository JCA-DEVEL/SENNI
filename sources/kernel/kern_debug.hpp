/**
 * Project:  Senni
 * File:     kern_debug.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/types.hpp>

namespace ng { namespace kern {

    /**
     * @brief Kernel panic
     *
     * @param file Filename
     * @param line Line
     * @param func Function name
     * @param fmt Format string
     * @param ... Arguments
     */
    [[noreturn]] void Panic(const char *file, u32 line, const char *func, const char *fmt, ...);

    /**
     * @brief Kernel log
     *
     * @param file Filename
     * @param line Line
     * @param func Function name
     * @param fmt Format string
     * @param ... Arguments
     */
    void Log(const char *file, u32 line, const char *func, const char *fmt, ...);

}} // namespace ng::kern

#define NG_KERN_LOG(...) ::ng::kern::Log(__FILE_NAME__, __LINE__, __FUNCTION__, __VA_ARGS__)

#define NG_KERN_PANIC(...) ::ng::kern::Panic(__FILE_NAME__, __LINE__, __FUNCTION__, __VA_ARGS__)

#define NG_KERN_WARN(...) NG_KERN_LOG("[Warn] " __VA_ARGS__)
