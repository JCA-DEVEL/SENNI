/**
 * Project:  Senni
 * File:     kern_serial.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_serial.hpp"
#include "kern_cpu.hpp"
#include <ng/assert.hpp>
#include <ng/result.hpp>

namespace ng { namespace kern {

    Serial::Serial() : m_initialized(false) {}

    Serial::~Serial() {}

    Status Serial::Initialize() {
        if (m_initialized)
            return Status::Success();

        cpu::Outb(COM1_PORT + 1, 0x00);
        cpu::Outb(COM1_PORT + 3, 0x80);
        cpu::Outb(COM1_PORT + 0, 0x01);
        cpu::Outb(COM1_PORT + 1, 0x00);
        cpu::Outb(COM1_PORT + 3, 0x03);
        cpu::Outb(COM1_PORT + 2, 0xC7);
        cpu::Outb(COM1_PORT + 4, 0x0B);
        cpu::Outb(COM1_PORT + 4, 0x1E);
        cpu::Outb(COM1_PORT + 0, 0xAE);
        if (cpu::Inb(COM1_PORT) != 0xAE) {
            return Status::InternalError();
        }
        cpu::Outb(COM1_PORT + 4, 0x0F);

        m_initialized = true;

        return Status::Success();
    }

    void Serial::SendByte(u8 byte) {
        if (!m_initialized)
            return;

        while ((cpu::Inb(COM1_PORT + 5) & 0x20) == 0)
            ;
        cpu::Outb(COM1_PORT, byte);
    }

    void Serial::SendString(const char *str) {
        while (*str != '\0')
            SendByte(*str++);
    }

    u8 Serial::ReceiveByte() {
        NG_ASSERT(m_initialized);

        while ((cpu::Inb(COM1_PORT + 5) & 0x01) == 0)
            ;
        return cpu::Inb(COM1_PORT);
    }

}} // namespace ng::kern
