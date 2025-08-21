/**
 * Project:  Senni
 * File:     kern_kernel.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_kernel.hpp"
#include "kern_crt.hpp"
#include "kern_debug.hpp"
#include "kern_limine.hpp"
#include "kern_pageallocator.hpp"
#include "kern_print.hpp"
#include "x86_64/kern_gdt.hpp"
#include "x86_64/kern_interrupt.hpp"
#include "x86_64/kern_pagetable.hpp"
#include "x86_64/kern_serial.hpp"
#include <ng/result.hpp>

namespace ng { namespace kern {

    Serial        Kernel::m_serial;
    PageAllocator Kernel::m_pageAllocator;

    void Kernel::Initialize() {
        crt::Initialize();

        NG_STATUS_ASSERT(GetSerial().Initialize());

        PrintBanner();

        limine::AssertBaseRevisionSupported();

        limine::FetchHhdmOffset();

        gdt::Initialize();

        interrupt::Initialize();

        GetPageAllocator().Initialize();

        PageTable table = NG_RESULT_GET_OR_ASSERT(PageTable::Create());

        table.SetupDefaultMapping();

        table.Load();

        NG_KERN_LOG("test page fault");

        vu8 *p = nullptr;
        *p     = 0;

        NG_KERN_LOG("done");

        cpu::Hcf();
    }

    void Kernel::PrintBanner() {
        Kprintf("<<<BOOT>>>\nSENNI " NG_GIT_STRING " " NG_BUILD_TYPE " " NG_BUILD_DATE "\nCopyright (C) 2025 JCA. All Rights Reserved.\n");
    }

}} // namespace ng::kern
