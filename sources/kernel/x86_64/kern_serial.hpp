/**
 * Project:  Senni
 * File:     kern_serial.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/result.hpp>
#include <ng/types.hpp>

namespace ng { namespace kern {

    /**
     * @brief Serial device
     *
     */
    class Serial {
      public:
        explicit Serial();
        ~Serial();

        /**
         * @brief Initialize serial
         *
         * @return Status
         */
        Status Initialize();

        /**
         * @brief Send byte to serial port
         *
         * @param byte Byte to send
         */
        void SendByte(u8 byte);
        /**
         * @brief Send string to serial port
         *
         * @param str String
         */
        void SendString(const char *str);

        /**
         * @brief Receive byte from serial port
         *
         * @return u8 Byte
         */
        u8 ReceiveByte();

      private:
        static constexpr u16 COM1_PORT = 0x3F8;

        bool m_initialized;
    };

}} // namespace ng::kern
