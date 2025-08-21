/**
 * Project:  Senni
 * File:     kern_gdt.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/types.hpp>

namespace ng { namespace kern { namespace gdt {

    namespace detail {
        enum : u8 {
            AccessPresent    = 0x80,
            AccessRing0      = 0x00,
            AccessRing3      = 0x60,
            AccessSystem     = 0x00,
            AccessCodeOrData = 0x10,
        };

        enum : u8 {
            TypeCodeExecRead  = 0x0A,
            TypeDataReadWrite = 0x02,
            TypeTssAvailable  = 0x09,
        };

        constexpr u8 ACCESS_TSS         = AccessPresent | AccessRing0 | AccessSystem | TypeTssAvailable;
        constexpr u8 ACCESS_KERNEL_CODE = AccessPresent | AccessRing0 | AccessCodeOrData | TypeCodeExecRead;
        constexpr u8 ACCESS_KERNEL_DATA = AccessPresent | AccessRing0 | AccessCodeOrData | TypeDataReadWrite;
        constexpr u8 ACCESS_USER_CODE   = AccessPresent | AccessRing3 | AccessCodeOrData | TypeCodeExecRead;
        constexpr u8 ACCESS_USER_DATA   = AccessPresent | AccessRing3 | AccessCodeOrData | TypeDataReadWrite;

        constexpr u8 FLAG_LONG_MODE = 0x20;
    } // namespace detail

    enum Selector : u8 {
        SelectorNull       = 0x00,
        SelectorKernelCode = 0x08,
        SelectorKernelData = 0x10,
        SelectorUserCode   = 0x18,
        SelectorUserData   = 0x20,
        SelectorTss        = 0x28
    };

    /**
     * @brief Global Descriptor Table entry
     *
     */
    struct GdtEntry {
        u16 LimitLow;
        u16 BaseLow;
        u8  BaseMid;
        u8  Access;
        u8  LimitHigh : 4;
        u8  Flags     : 4;
        u8  BaseHigh;

        constexpr static GdtEntry Make(u32 base, u32 limit, u8 access, u8 flags) {
            return GdtEntry{
                .LimitLow  = static_cast<u16>(limit),
                .BaseLow   = static_cast<u16>(base),
                .BaseMid   = static_cast<u8>(base >> 16),
                .Access    = access,
                .LimitHigh = static_cast<u8>(limit >> 16),
                .Flags     = static_cast<u8>(flags >> 4),
                .BaseHigh  = static_cast<u8>(base >> 24),
            };
        }
    };
    static_assert(sizeof(GdtEntry) == 8);

    /**
     * @brief TSS entry
     *
     */
    struct TssEntry {
        GdtEntry Low;
        u32      BaseUpper;
        u32      Reserved;

        constexpr TssEntry(uptr tss, u32 limit) : Low(GdtEntry::Make(tss, limit, detail::ACCESS_TSS, 0)), BaseUpper(tss >> 32), Reserved(0) {}
    } __attribute__((packed));
    static_assert(sizeof(TssEntry) == 0x10);

    /**
     * @brief Global Descriptor Table
     *
     */
    struct GdtTable {
        GdtEntry entries[5];
        TssEntry tss;

        void Load() const;
    } __attribute__((packed));

    /**
     * @brief Initialize Global Descriptor Table
     *
     */
    void Initialize();

}}} // namespace ng::kern::gdt
