/**
 * Project:  Senni
 * File:     kern_kmain.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_constants.hpp"
#include "kern_kernel.hpp"
#include "x86_64/kern_cpu.hpp"

namespace ng { namespace kern {

    extern "C" [[noreturn]] void KMain(void) {
        cpu::reg::rsp::Write(KERNEL_STACK_END);
        Kernel::Initialize();
    }

}} // namespace ng::kern
