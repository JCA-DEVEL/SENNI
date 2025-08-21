/**
 * Project:  Senni
 * File:     kern_cpu.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_cpu.hpp"

namespace ng { namespace kern { namespace cpu {

    __attribute__((naked)) void Hcf() {
        asm volatile("1:\n"
                     "cli\n"
                     "hlt\n"
                     "jmp 1b\n");
    }

}}} // namespace ng::kern::cpu
