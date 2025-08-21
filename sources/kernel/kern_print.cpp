/**
 * Project:  Senni
 * File:     kern_print.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_print.hpp"
#include "kern_kernel.hpp"
#include <ng/util.hpp>

#define NANOPRINTF_IMPLEMENTATION
#define NANOPRINTF_VISIBILITY_STATIC                 /* isolate to translation unit */
#define NANOPRINTF_USE_FIELD_WIDTH_FORMAT_SPECIFIERS 1
#define NANOPRINTF_USE_PRECISION_FORMAT_SPECIFIERS   0
#define NANOPRINTF_USE_FLOAT_FORMAT_SPECIFIERS       0
#define NANOPRINTF_USE_LARGE_FORMAT_SPECIFIERS       1
#define NANOPRINTF_USE_SMALL_FORMAT_SPECIFIERS       1
#define NANOPRINTF_USE_BINARY_FORMAT_SPECIFIERS      1
#define NANOPRINTF_USE_WRITEBACK_FORMAT_SPECIFIERS   0
#define NANOPRINTF_USE_ALT_FORM_FLAG                 0
#include <npf/nanoprintf.h>

namespace ng { namespace kern {

    namespace {
        void PutcShim(int c, void *ctx) {
            NG_UNUSED(ctx);
            Kputc(static_cast<char>(c));
        }
    } // namespace

    void Kputc(char c) {
        auto &serial = Kernel::GetSerial();
        serial.SendByte(c);
    }

    void Kvprintf(const char *fmt, va_list args) { npf_vpprintf(PutcShim, nullptr, fmt, args); }

    void Kprintf(const char *fmt, ...) {
        va_list args;
        va_start(args, fmt);
        Kvprintf(fmt, args);
        va_end(args);
    }

    s32 Ksnprintf(char *buf, size_t len, const char *fmt, ...) {
        va_list args;
        va_start(args, fmt);
        s32 ret = npf_vsnprintf(buf, len, fmt, args);
        va_end(args);
        return ret;
    }

}} // namespace ng::kern
