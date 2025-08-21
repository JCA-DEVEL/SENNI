/**
 * Project:  Senni
 * File:     kern_debug.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_debug.hpp"
#include "kern_print.hpp"
#include "x86_64/kern_cpu.hpp"
#ifdef NG_KERN_TEST
#include "test/kern_test.hpp"
#endif

namespace ng { namespace kern {

    namespace {
        bool s_panicked = false;
    } // namespace

    void Panic(const char *file, u32 line, const char *func, const char *fmt, ...) {
        if (s_panicked) {
            cpu::Hcf();
        }
        s_panicked = true;
        va_list args;
        va_start(args, fmt);
        Kprintf("[KernelPanic] %s:%u %s: ", file, line, func);
        Kvprintf(fmt, args);
        Kprintf("\n");
        va_end(args);
#ifdef NG_KERN_TEST
        test::SignalFailure();
#endif
        cpu::Hcf();
    }

    void Log(const char *file, u32 line, const char *func, const char *fmt, ...) {
        va_list args;
        va_start(args, fmt);
        Kprintf("%s:%u %s: ", file, line, func);
        Kvprintf(fmt, args);
        Kprintf("\n");
        va_end(args);
    }

}} // namespace ng::kern
