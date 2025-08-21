/**
 * Project:  Senni
 * File:     types.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <stddef.h>
#include <stdint.h>

typedef uint8_t     u8;   // 8-bit unsigned integer
typedef uint16_t    u16;  // 16-bit unsigned integer
typedef uint32_t    u32;  // 32-bit unsigned integer
typedef uint64_t    u64;  // 64-bit unsigned integer
typedef __uint128_t u128; // 128-bit unsigned integer

typedef int8_t     s8;   // 8-bit signed integer
typedef int16_t    s16;  // 16-bit signed integer
typedef int32_t    s32;  // 32-bit signed integer
typedef int64_t    s64;  // 64-bit signed integer
typedef __int128_t s128; // 128-bit signed integer

typedef uintptr_t uptr; // Unsigned pointer
typedef intptr_t  sptr; // Signed pointer

typedef volatile uint8_t  vu8;  // 8-bit unsigned volatile integer
typedef volatile uint16_t vu16; // 16-bit unsigned volatile integer
typedef volatile uint32_t vu32; // 32-bit unsigned volatile integer
typedef volatile uint64_t vu64; // 64-bit unsigned volatile integer

typedef volatile int8_t  vs8;  // 8-bit signed volatile integer
typedef volatile int16_t vs16; // 16-bit signed volatile integer
typedef volatile int32_t vs32; // 32-bit signed volatile integer
typedef volatile int64_t vs64; // 64-bit signed volatile integer
