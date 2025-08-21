/**
 * Project:  Senni
 * File:     kern_interrupt.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_interrupt.hpp"
#include "../kern_debug.hpp"
#include "kern_cpu.hpp"
#include <ng/types.hpp>
#include <ng/util.hpp>

#define PIC1_COMMAND     0x20
#define PIC1_DATA        0x21
#define PIC2_COMMAND     0xA0
#define PIC2_DATA        0xA1
#define ICW1_INIT        0x10
#define ICW1_ICW4        0x01
#define ICW4_8086        0x01
#define PIC1_OFFSET      0x20
#define PIC2_OFFSET      0x28
#define PIC1_CASCADE_IRQ 0x04
#define PIC2_IDENTITY    0x02
#define PIC_EOI          0x20

namespace ng { namespace kern { namespace interrupt {

    namespace {
        Idt s_table;
    } // namespace

    namespace pic {
        static inline bool IrqIsSlave(Irq irq) { return static_cast<u8>(irq) >= 8; }

        /**
         * @brief Signal end of interrupt
         *
         * @param irq IRQ no.
         */
        [[maybe_unused]] static void SendEoi(Irq irq) {
            if (IrqIsSlave(irq)) {
                cpu::Outb(PIC2_COMMAND, PIC_EOI);
            }
            cpu::Outb(PIC1_COMMAND, PIC_EOI);
        }

        static inline void IoDelay() { cpu::Outb(0x80, 0); }

        static inline void StartInitialization() {
            cpu::Outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
            cpu::Outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
            IoDelay();
        }

        static inline void SetVectorOffsets() {
            cpu::Outb(PIC1_DATA, PIC1_OFFSET);
            cpu::Outb(PIC2_DATA, PIC2_OFFSET);
            IoDelay();
        }

        static inline void ConfigureCascading() {
            cpu::Outb(PIC1_DATA, PIC1_CASCADE_IRQ);
            cpu::Outb(PIC2_DATA, PIC2_IDENTITY);
            IoDelay();
        }

        static inline void SetMode8086() {
            cpu::Outb(PIC1_DATA, ICW4_8086);
            cpu::Outb(PIC2_DATA, ICW4_8086);
            IoDelay();
        }

        static void MasksSave(u8 &mask1, u8 &mask2) {
            mask1 = cpu::Inb(PIC1_DATA);
            mask2 = cpu::Inb(PIC2_DATA);
        }

        static void MasksRestore(u8 mask1, u8 mask2) {
            cpu::Outb(PIC1_DATA, mask1);
            cpu::Outb(PIC2_DATA, mask2);
        }

        static void Configure() {
            u8 mask1;
            u8 mask2;
            MasksSave(mask1, mask2);

            StartInitialization();
            SetVectorOffsets();
            ConfigureCascading();
            SetMode8086();

            MasksRestore(mask1, mask2);
        }

        /**
         * @brief Unmask IRQ
         *
         * @param irq IRQ no.
         */
        void UnmaskIrq(Irq irq) {
            u16 port     = IrqIsSlave(irq) ? PIC2_DATA : PIC1_DATA;
            u8  localIrq = IrqIsSlave(irq) ? static_cast<u8>(irq) - 8 : static_cast<u8>(irq);
            u8  value    = cpu::Inb(port) & ~(1 << localIrq);
            cpu::Outb(port, value);
        }

        /**
         * @brief Mask IRQ
         *
         * @param irq IRQ no.
         */
        void MaskIrq(Irq irq) {
            u16 port     = IrqIsSlave(irq) ? PIC2_DATA : PIC1_DATA;
            u8  localIrq = IrqIsSlave(irq) ? static_cast<u8>(irq) - 8 : static_cast<u8>(irq);
            u8  value    = cpu::Inb(port) | (1 << localIrq);
            cpu::Outb(port, value);
        }

        /**
         * @brief Check if IRQ is masked
         *
         * @param irq IRQ no.
         * @return true if masked
         * @return false if not masked
         */
        bool IsIrqMasked(Irq irq) {
            u16 port     = IrqIsSlave(irq) ? PIC2_DATA : PIC1_DATA;
            u8  localIrq = IrqIsSlave(irq) ? static_cast<u8>(irq) - 8 : static_cast<u8>(irq);
            u8  value    = cpu::Inb(port);
            return (value & (1 << localIrq)) != 0;
        }
    } // namespace pic

    void Idt::SetHandler(Vector vec, void *handler) {
        GateDescriptor &entry = entries[static_cast<size_t>(vec)];
        NG_ASSERTF(entry.IsNull(), "handler for vector %u is duplicate", vec);
        GateType gateType = vec < Vector::Timer ? GateType::Trap : GateType::Interrupt;
        entry.SetHandler(handler, gateType);
    }

    namespace handlers {
        [[noreturn]] static __attribute__((interrupt)) void Breakpoint(InterruptFrame *frame) {
            NG_UNUSED(frame);
            NG_KERN_PANIC("breakpoint");
        }

        [[noreturn]] static __attribute__((interrupt)) void DoubleFault(InterruptFrame *frame) {
            NG_UNUSED(frame);
            NG_KERN_PANIC("double fault");
        }

        [[noreturn]] static __attribute__((interrupt)) void GeneralProtection(InterruptFrame *frame) {
            NG_UNUSED(frame);
            NG_KERN_PANIC("general protection fault");
        }

        [[noreturn]] static __attribute__((interrupt)) void PageFault(InterruptFrame *frame, u64 code) {
            NG_UNUSED(frame);

            char desc[NG_FORMAT_FLAGS_BUF_SIZE];

            NG_FORMAT_FLAGS(desc, code,
                            NG_FORMAT_FLAG(PF_PROTECTION_VIOLATION); //
                            NG_FORMAT_FLAG(PF_CAUSED_BY_WRITE)       //
                            NG_FORMAT_FLAG(PF_USER_MODE)             //
                            NG_FORMAT_FLAG(PF_MALFORMED_TABLE)       //
                            NG_FORMAT_FLAG(PF_INSTRUCTION_FETCH)     //
                            NG_FORMAT_FLAG(PF_PROTECTION_KEY)        //
                            NG_FORMAT_FLAG(PF_SHADOW_STACK)          //
                            NG_FORMAT_FLAG(PF_SGX)                   //
                            NG_FORMAT_FLAG(PF_RMP));

            NG_KERN_PANIC("page fault (code=0x%0llX, %s)", code, desc);
        }
    } // namespace handlers

    void Initialize() {
        s_table.SetHandler(Vector::Breakpoint, handlers::Breakpoint);
        s_table.SetHandler(Vector::DoubleFault, handlers::DoubleFault);
        s_table.SetHandler(Vector::GeneralProtection, handlers::GeneralProtection);
        s_table.SetHandler(Vector::PageFault, handlers::PageFault);
        s_table.Load();
        pic::Configure();
        EnableInterrupts();
        NG_KERN_LOG("initialized");
    }

}}} // namespace ng::kern::interrupt
