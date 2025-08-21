/**
 * Project:  Senni
 * File:     kern_interrupt.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "../kern_print.hpp"
#include "kern_cpu.hpp"
#include "kern_gdt.hpp"
#include <ng/assert.hpp>
#include <ng/types.hpp>

namespace ng { namespace kern { namespace interrupt {

    /**
     * @brief Interrupt vector
     *
     */
    enum class Vector : u8 {
        DivByZero          = 0x00,
        Debug              = 0x01,
        Nmi                = 0x02,
        Breakpoint         = 0x03,
        Overflow           = 0x04,
        Bounds             = 0x05,
        InvalidOpcode      = 0x06,
        DeviceNotAvailable = 0x07,
        DoubleFault        = 0x08,
        CoprocessorOverrun = 0x09,
        InvalidTss         = 0x0A,
        SegmentNotPresent  = 0x0B,
        StackSegmentFault  = 0x0C,
        GeneralProtection  = 0x0D,
        PageFault          = 0x0E,
        FpuError           = 0x10,
        AlignmentCheck     = 0x11,
        MachineCheck       = 0x12,
        SimdFloatException = 0x13,
        Timer              = 0x20,
        Ps2Keyboard        = 0x21,
        Cascade            = 0x22,
        Com2               = 0x23,
        Com1               = 0x24,
        Lpt2               = 0x25,
        Floppy             = 0x26,
        Lpt1               = 0x27,
        CmosRtc            = 0x28,
        Periph1            = 0x29,
        Periph2            = 0x2A,
        Periph3            = 0x2B,
        Ps2Mouse           = 0x2C,
        Fpu                = 0x2D,
        AtaPrimary         = 0x2E,
        AtaSecondary       = 0x2F,
    };

    constexpr u64 PF_PROTECTION_VIOLATION = 1ULL;
    constexpr u64 PF_CAUSED_BY_WRITE      = 1ULL << 1;
    constexpr u64 PF_USER_MODE            = 1ULL << 2;
    constexpr u64 PF_MALFORMED_TABLE      = 1ULL << 3;
    constexpr u64 PF_INSTRUCTION_FETCH    = 1ULL << 4;
    constexpr u64 PF_PROTECTION_KEY       = 1ULL << 5;
    constexpr u64 PF_SHADOW_STACK         = 1ULL << 6;
    constexpr u64 PF_SGX                  = 1ULL << 15;
    constexpr u64 PF_RMP                  = 1ULL << 31;

    /**
     * @brief Interrupt frame
     *
     */
    struct InterruptFrame;

    /**
     * @brief Pointer to interrupt handler
     *
     */
    using InterruptHandler = void (*)(InterruptFrame *);
    /**
     * @brief Pointer to interrupt handler with status argument
     *
     */
    using InterruptHandlerWithStatus = void (*)(InterruptFrame *, u64 code);

    /**
     * @brief Interrupt gate type
     *
     */
    enum class GateType : u8 {
        /**
         * @brief Interrupt is hardware interrupt
         *
         */
        Interrupt = 0x0E,
        /**
         * @brief Interrupt is trap
         *
         */
        Trap = 0x0F
    };

    /**
     * @brief Interrupt Descriptor Table entry
     *
     */
    union GateDescriptor {
        u128 All;
        struct {
            u16 OffsetLow  : 16;
            u16 Selector   : 16;
            u8  Ist        : 3;
            u8  Reserved0  : 5;
            u8  Type       : 4;
            u8  Reserved1  : 1;
            u8  Dpl        : 2;
            u8  Present    : 1;
            u16 OffsetMid  : 16;
            u32 OffsetHigh : 32;
            u32 Reserved2  : 32;
        } __attribute__((packed));

        /**
         * @brief Initialize NULL gate descriptor
         *
         */
        constexpr GateDescriptor() : All(0) {}

        /**
         * @brief Set the address of the handler function
         *
         * @param offset
         */
        void SetHandlerOffset(uptr offset) {
            OffsetLow  = offset & 0xFFFF;
            OffsetMid  = (offset >> 16) & 0xFFFF;
            OffsetHigh = (offset >> 32) & 0xFFFFFFFF;
        }

        /**
         * @brief Set the segment selector of the gate
         *
         * @param selector
         */
        void SetSelector(u16 selector) { Selector = selector; }

        /**
         * @brief Set the type of the gate
         *
         * @param type Gate type
         */
        void SetGateType(GateType type) { Type = static_cast<u8>(type); }

        /**
         * @brief Mark the gate as present or not
         *
         * @param present
         */
        void SetPresent(bool present) { Present = present ? 1 : 0; }

        /**
         * @brief Set if gate is User Mode
         *
         * @param userMode If true, set DPL to 3 (user mode), Otherwise, the DPL is clear.
         */
        void SetUserMode(bool userMode) { Dpl = userMode ? 3 : 0; }

        /**
         * @brief Check if the gate is NULL
         *
         * @return true
         * @return false
         */
        bool IsNull() const { return All == 0; }

        /**
         * @brief Set the Handler function of the gate
         *
         * @param handler
         * @param gateType
         */
        void SetHandler(void *handler, GateType gateType) {
            SetHandlerOffset(reinterpret_cast<uptr>(handler));
            SetSelector(gdt::SelectorKernelCode);
            SetGateType(gateType);
            SetUserMode(false);
            SetPresent(true);
        }

        /**
         * @brief Debug print the gate descriptor
         *
         */
        void Show() const {
            Kprintf("=== GateDescriptor (addr=0x%p) ===\n", this);
            Kprintf("Selector: 0x%x\n", Selector);
            Kprintf("Ist:      0x%x\n", Ist);
            Kprintf("Type:     0x%x\n", Type);
            Kprintf("Dpl:      0x%x\n", Dpl);
            Kprintf("Present:  0x%x\n", Present);
            Kprintf("Handler:  0x%p\n",
                    (static_cast<uptr>(OffsetLow) | (static_cast<uptr>(OffsetMid) << 16) | (static_cast<uptr>(OffsetHigh) << 32)));
        }
    };
    static_assert(sizeof(GateDescriptor) == 0x10);

    struct Idt {
        GateDescriptor entries[256];

        void SetHandler(Vector vec, void *handler);

        void SetHandler(Vector vec, InterruptHandler handler) { SetHandler(vec, reinterpret_cast<void *>(handler)); }
        void SetHandler(Vector vec, InterruptHandlerWithStatus handler) { SetHandler(vec, reinterpret_cast<void *>(handler)); }

        void Load() const { cpu::reg::Idt(sizeof(entries) - 1, reinterpret_cast<uptr>(this)).Write(); }
    } __attribute__((aligned(0x10)));

    /**
     * @brief Initialize INTERRUPT subsystem
     *
     */
    void Initialize();

    /**
     * @brief Enable interrupts
     *
     */
    inline void EnableInterrupts() { asm volatile("sti"); }

    /**
     * @brief Disable interrupts
     *
     */
    inline void DisableInterrupts() { asm volatile("cli"); }

    /**
     * @brief Check if interrupts are enabled
     *
     * @return true
     * @return false
     */
    inline bool AreInterruptsEnabled() { return cpu::reg::Rflags::Read().InterruptEnable; }

    namespace pic {
        /**
         * @brief IRQ number
         *
         */
        enum class Irq : u8 {
            Timer        = 0x00,
            Ps2Keyboard  = 0x01,
            Cascade      = 0x02,
            Com2         = 0x03,
            Com1         = 0x04,
            Lpt2         = 0x05,
            Floppy       = 0x06,
            Lpt1         = 0x07,
            CmosRtc      = 0x08,
            Periph1      = 0x09,
            Periph2      = 0x0A,
            Periph3      = 0x0B,
            Ps2Mouse     = 0x0C,
            Fpu          = 0x0D,
            AtaPrimary   = 0x0E,
            AtaSecondary = 0x0F,
        };

        /**
         * @brief Unmask IRQ
         *
         * @param irq IRQ no.
         */
        void UnmaskIrq(Irq irq);

        /**
         * @brief Mask IRQ
         *
         * @param irq IRQ no.
         */
        void MaskIrq(Irq irq);

        /**
         * @brief Check if IRQ is masked
         *
         * @param irq IRQ no.
         * @return true if masked
         * @return false if not masked
         */
        bool IsIrqMasked(Irq irq);
    } // namespace pic

}}} // namespace ng::kern::interrupt
