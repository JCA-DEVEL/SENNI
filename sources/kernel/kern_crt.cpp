/**
 * Project:  Senni
 * File:     kern_crt.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_crt.hpp"
#include "kern_debug.hpp"

// NOLINTBEGIN(bugprone-reserved-identifier)

uptr __stack_chk_guard = 0x7057078b60495fd0;

extern void (*__init_array[])();
extern void (*__init_array_end[])();

extern "C" void *__dso_handle;

extern "C" int atexit(void (*)(void *), void *, void *) { return 0; }

extern "C" [[noreturn]] void __cxa_pure_virtual() { NG_KERN_PANIC("pure virtual called"); }

extern "C" [[noreturn]] void __stack_chk_fail() { NG_KERN_PANIC("stack smashed (addr=0x%p)", __builtin_return_address(0)); }

// NOLINTEND(bugprone-reserved-identifier)

namespace ng { namespace kern { namespace crt {

    namespace {
        void CallStaticInitializers() {
            for (void (**init)(void) = __init_array; init < __init_array_end; init++)
                (*init)();
        };
    } // namespace

    void Initialize() { CallStaticInitializers(); }

}}} // namespace ng::kern::crt
