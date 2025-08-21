/**
 * Project:  Senni
 * File:     kern_gdt.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_gdt.hpp"
#include "kern_cpu.hpp"

namespace ng { namespace kern { namespace gdt {

    constexpr static GdtEntry s_entryNull       = GdtEntry::Make(0x0000, 0x00000000, 0x00, 0x00);
    constexpr static GdtEntry s_entryKernelCode = GdtEntry::Make(0x0000, 0x000FFFFF, detail::ACCESS_KERNEL_CODE, detail::FLAG_LONG_MODE);
    constexpr static GdtEntry s_entryKernelData = GdtEntry::Make(0x0000, 0x000FFFFF, detail::ACCESS_KERNEL_DATA, 0x00);
    constexpr static GdtEntry s_entryUserCode   = GdtEntry::Make(0x0000, 0x000FFFFF, detail::ACCESS_USER_CODE, detail::FLAG_LONG_MODE);
    constexpr static GdtEntry s_entryUserData   = GdtEntry::Make(0x0000, 0x000FFFFF, detail::ACCESS_USER_DATA, 0x00);
    constexpr static TssEntry s_entryTss(0, 0);

    constexpr static GdtTable s_gdtTable = {
        .entries =
            {
                s_entryNull,
                s_entryKernelCode,
                s_entryKernelData,
                s_entryUserCode,
                s_entryUserData,
            },
        .tss = s_entryTss,
    };

    void GdtTable::Load() const {
        cpu::reg::Gdt(sizeof(GdtTable) - 1, reinterpret_cast<uptr>(this)).Write();
        cpu::reg::cs::Write(SelectorKernelCode);
        cpu::reg::ds::Write(SelectorKernelData);
        cpu::reg::es::Write(SelectorKernelData);
        cpu::reg::ss::Write(SelectorKernelData);
    }

    void Initialize() { s_gdtTable.Load(); }

}}} // namespace ng::kern::gdt
