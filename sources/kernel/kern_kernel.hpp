/**
 * Project:  Senni
 * File:     kern_kernel.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "kern_pageallocator.hpp"
#include "x86_64/kern_serial.hpp"

namespace ng { namespace kern {

    class Kernel {
      public:
        /**
         * @brief Initialize kernel
         *
         */
        [[noreturn]] static void Initialize();

        static Serial        &GetSerial() { return m_serial; }
        static PageAllocator &GetPageAllocator() { return m_pageAllocator; }

      private:
        static void PrintBanner();

        static Serial        m_serial;
        static PageAllocator m_pageAllocator;
    };

}} // namespace ng::kern
