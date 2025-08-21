/**
 * Project:  Senni
 * File:     kern_memory.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include <ng/memory.hpp>

// NOLINTBEGIN(readability-implicit-bool-conversion)

namespace ng {

    char *strcpy(char *dest, const char *src) {
        char *retval = dest;
        while ((*dest++ = *src++))
            ;
        return retval;
    }

    char *strcat(char *dest, const char *src) {
        char *retval = dest;
        while (*dest)
            ++dest;
        while ((*dest++ = *src++))
            ;
        return retval;
    }

    void *memcpy(void *dest, const void *src, size_t n) {
        const u8 *pSrc  = (const u8 *)src;
        u8       *pDest = (u8 *)dest;
        for (size_t i = 0; i < n; ++i) {
            pDest[i] = pSrc[i];
        }
        return dest;
    }

    void *memset(void *s, int c, size_t n) {
        u8 *p = (u8 *)s;
        while (n--) {
            *p++ = (u8)c;
        }
        return s;
    }

    size_t strlen(const char *s) {
        size_t n = 0;
        while (*s++)
            n++;
        return n;
    }

    int strcmp(const char *s1, const char *s2) {
        while (*s1 && (*s1 == *s2)) {
            s1++;
            s2++;
        }
        return (unsigned char)*s1 - (unsigned char)*s2;
    }

    size_t strcspn(const char *s, const char *reject) {
        const char *p;
        size_t      count = 0;
        while (*s) {
            for (p = reject; *p; ++p) {
                if (*s == *p)
                    return count;
            }
            ++s;
            ++count;
        }
        return count;
    }

    int strncmp(const char *s1, const char *s2, size_t n) {
        while (n-- && *s1 && *s2) {
            if (*s1 != *s2)
                return (unsigned char)*s1 - (unsigned char)*s2;
            s1++;
            s2++;
        }
        if (n == (size_t)-1)
            return 0;
        return (unsigned char)*s1 - (unsigned char)*s2;
    }

    int memcmp(const void *s1, const void *s2, size_t n) {
        while (n-- && *(u8 *)s1 == *(u8 *)s2) {
            s1 = (const u8 *)s1 + 1;
            s2 = (const u8 *)s2 + 1;
        }
        if (n == (size_t)-1)
            return 0;
        return *(u8 *)s1 - *(u8 *)s2;
    }

    char *strncat(char *dest, const char *src, size_t n) {
        char *retval = dest;
        while (*dest)
            ++dest;
        while (n-- && *src) {
            *dest++ = *src++;
        }
        *dest = '\0';
        return retval;
    }

} // namespace ng

// NOLINTEND(readability-implicit-bool-conversion)
