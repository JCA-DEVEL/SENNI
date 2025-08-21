/**
 * Project:  Senni
 * File:     kern_limine.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "kern_addr.hpp"
#include "kern_memorymap.hpp"

namespace ng { namespace kern { namespace limine {

    /**
     * @brief Assert the limine base revision is supported.
     *
     */
    void AssertBaseRevisionSupported();

    /**
     * @brief Fetch higher-half direct map offset from limine.
     *
     */
    void FetchHhdmOffset();

    /**
     * @brief Get the physical base address of the kernel
     *
     * @return PhysAddr
     */
    PhysAddr GetKernelPhysBase();

    /**
     * @brief Get the memory map from limine
     *
     */
    MemoryMap GetMemoryMap();

}}} // namespace ng::kern::limine
