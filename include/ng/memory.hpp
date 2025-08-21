/**
 * Project:  Senni
 * File:     memory.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/types.hpp>

namespace ng {

    /**
     * @brief strcpy
     *
     * @param dest
     * @param src
     * @return char*
     */
    extern "C" char *strcpy(char *dest, const char *src);

    /**
     * @brief strcat
     *
     * @param dest
     * @param src
     * @return char*
     */
    extern "C" char *strcat(char *dest, const char *src);

    /**
     * @brief memcpy
     *
     * @param dest
     * @param src
     * @param n
     * @return void*
     */
    extern "C" void *memcpy(void *dest, const void *src, size_t n);

    /**
     * @brief memset
     *
     * @param s
     * @param c
     * @param n
     * @return void*
     */
    extern "C" void *memset(void *s, int c, size_t n);

    /**
     * @brief strlen
     *
     * @param s
     * @return size_t
     */
    extern "C" size_t strlen(const char *s);

    /**
     * @brief strcmp
     *
     * @param s1
     * @param s2
     * @return int
     */
    extern "C" int strcmp(const char *s1, const char *s2);

    /**
     * @brief strcspn
     *
     * @param s
     * @param reject
     * @return size_t
     */
    extern "C" size_t strcspn(const char *s, const char *reject);

    /**
     * @brief strncmp
     *
     * @param s1
     * @param s2
     * @param n
     * @return int
     */
    extern "C" int strncmp(const char *s1, const char *s2, size_t n);

    /**
     * @brief memcmp
     *
     * @param s1
     * @param s2
     * @param n
     * @return int
     */
    extern "C" int memcmp(const void *s1, const void *s2, size_t n);

    /**
     * @brief strncat
     *
     * @param dest
     * @param src
     * @param n
     * @return char*
     */
    extern "C" char *strncat(char *dest, const char *src, size_t n);

} // namespace ng
