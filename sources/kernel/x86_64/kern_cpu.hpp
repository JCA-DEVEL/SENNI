/**
 * Project:  Senni
 * File:     kern_cpu.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include "../kern_addr.hpp"
#include <ng/traits.hpp>
#include <ng/types.hpp>

namespace ng { namespace kern { namespace cpu {

    /**
     * @brief Disable interrupts and halt CPU
     *
     */
    [[noreturn]] void Hcf();

    /**
     * @brief Write byte to I/O port
     *
     * @param port I/O port
     * @param value Byte to write
     */
    inline void Outb(u16 port, u8 value) { asm volatile("outb %0, %1" : : "a"(value), "Nd"(port)); }

    /**
     * @brief Write word to I/O port
     *
     * @param port I/O port
     * @param value Word to write
     */
    inline void Outw(u16 port, u16 value) { asm volatile("outw %0, %1" : : "a"(value), "Nd"(port)); }

    /**
     * @brief Write long to I/O port
     *
     * @param port I/O port
     * @param value Long to write
     */
    inline void Outl(u16 port, u32 value) { asm volatile("outl %0, %1" : : "a"(value), "Nd"(port)); }

    /**
     * @brief Read byte from I/O port
     *
     * @param port I/O port
     * @return u8 Byte
     */
    inline u8 Inb(u16 port) {
        u8 ret;
        asm volatile("inb %1, %0" : "=a"(ret) : "dN"(port));
        return ret;
    }

    /**
     * @brief Read word from I/O port
     *
     * @param port I/O port
     * @return u16 Word
     */
    inline u16 Inw(u16 port) {
        u16 ret;
        asm volatile("inw %1, %0" : "=a"(ret) : "dN"(port));
        return ret;
    }

    /**
     * @brief Read long from I/O port
     *
     * @param port I/O port
     * @return u32 Long
     */
    inline u32 Inl(u16 port) {
        u32 ret;
        asm volatile("inl %1, %0" : "=a"(ret) : "dN"(port));
        return ret;
    }

    /**
     * @brief Invaidate a page in the core-local TLB
     *
     * @param page
     */
    inline void Invlpg(VirtAddr va) { asm volatile("invlpg %0" : : "m"(va)); }

    namespace reg {
        namespace cs {
            inline u16 Read() {
                u16 ret;
                asm volatile("mov %%cs, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(u16 value) {
                asm volatile("pushq %0\n"
                             "leaq 1f(%%rip), %%rax\n"
                             "pushq %%rax\n"
                             "lretq\n"
                             "1:\n"
                             :
                             : "i"(value)
                             : "rax", "memory");
            }
        }; // namespace cs

        namespace ds {
            inline u16 Read() {
                u16 ret;
                asm volatile("mov %%ds, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(u16 value) { asm volatile("mov %0, %%ds" : : "r"(value)); }
        }; // namespace ds

        namespace es {
            inline u16 Read() {
                u16 ret;
                asm volatile("mov %%es, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(u16 value) { asm volatile("mov %0, %%es" : : "r"(value)); }
        }; // namespace es

        namespace fs {
            inline u16 Read() {
                u16 ret;
                asm volatile("mov %%fs, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(u16 value) { asm volatile("mov %0, %%fs" : : "r"(value)); }
        }; // namespace fs

        namespace gs {
            inline u16 Read() {
                u16 ret;
                asm volatile("mov %%gs, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(u16 value) { asm volatile("mov %0, %%gs" : : "r"(value)); }
        }; // namespace gs

        namespace ss {
            inline u16 Read() {
                u16 ret;
                asm volatile("mov %%ss, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(u16 value) { asm volatile("mov %0, %%ss" : : "r"(value)); }
        }; // namespace ss

        namespace cr3 {
            inline PhysAddr Read() {
                PhysAddr ret;
                asm volatile("mov %%cr3, %0" : "=r"(ret));
                return ret;
            }

            inline void Write(PhysAddr value) { asm volatile("mov %0, %%cr3" : : "r"(value) : "memory"); }
        }; // namespace cr3

        namespace rsp {
            inline VirtAddr Read() {
                VirtAddr ret;
                asm volatile("mov %%rsp, %0" : "=r"(ret));
                return ret;
            }
            inline void Write(VirtAddr value) { asm volatile("mov %0, %%rsp" : : "r"(value) : "rsp"); }
        }; // namespace rsp

        /**
         * @brief Global Descriptor Table register
         *
         */
        struct Gdt {
            u16  Limit;
            uptr Offset;

            constexpr Gdt(u16 limit, uptr offset) : Limit(limit), Offset(offset) {}

            void Write() const { asm volatile("lgdt %0" : : "m"(*this)); }
        } __attribute__((packed));
        static_assert(sizeof(Gdt) == 0xA);

        /**
         * @brief IDT register
         *
         */
        struct Idt {
            u16  Limit;
            uptr Base;

            constexpr Idt(u16 limit, uptr offset) : Limit(limit), Base(offset) {}

            void Write() const { asm volatile("lidt %0" : : "m"(*this)); }
        } __attribute__((packed));

        union Rflags {
            u64 All;
            struct {
                u8  Carry                   : 1;
                u8  Reserved0               : 1;
                u8  Parity                  : 1;
                u8  Reserved1               : 1;
                u8  AuxiliaryCarry          : 1;
                u8  Reserved2               : 1;
                u8  Zero                    : 1;
                u8  Sign                    : 1;
                u8  Trap                    : 1;
                u8  InterruptEnable         : 1;
                u8  Direction               : 1;
                u8  Overflow                : 1;
                u8  IoPriv                  : 2;
                u8  NesterTask              : 1;
                u8  Reserved3               : 1;
                u8  Resume                  : 1;
                u8  V8086Mode               : 1;
                u8  AlignCheckAccessControl : 1;
                u8  VirtualInterrupt        : 1;
                u8  VirtualInterruptPending : 1;
                u8  Id                      : 1;
                u64 Reserved4               : 41;
            } __attribute__((packed));

            static Rflags Read() {
                Rflags ret;
                asm volatile("pushfq\n\t"
                             "pop %0"
                             : "=r"(ret.All)
                             :
                             : "memory");
                return ret;
            }
        };

    } // namespace reg

}}} // namespace ng::kern::cpu
