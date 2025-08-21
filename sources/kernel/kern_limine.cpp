/**
 * Project:  Senni
 * File:     kern_limine.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_limine.hpp"
#include "kern_addr.hpp"
#include "kern_memorymap.hpp"
#include <ng/assert.hpp>

#include <limine.h>

#define MEMMAP_ENTRIES_MAX 256

__attribute__((used, section(".limine_requests"))) static volatile LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests_"
                             "start"))) static volatile LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_"
                             "end"))) static volatile LIMINE_REQUESTS_END_MARKER;

__attribute__((used, section(".limine_requests"))) static volatile struct limine_memmap_request memmapRequest = {
    .id       = LIMINE_MEMMAP_REQUEST,
    .revision = 0,
    .response = 0,
};

__attribute__((used, section(".limine_requests"))) static volatile struct limine_hhdm_request hhdmRequest = {
    .id       = LIMINE_HHDM_REQUEST,
    .revision = 0,
    .response = 0,
};

__attribute__((used, section(".limine_requests"))) static volatile struct limine_kernel_address_request kernelAddressRequest = {
    .id       = LIMINE_KERNEL_ADDRESS_REQUEST,
    .revision = 0,
    .response = 0,
};

namespace ng { namespace kern { namespace limine {

    namespace {
        alignas(MemoryMapEntry) u8 s_entriesStorage[MEMMAP_ENTRIES_MAX * sizeof(MemoryMapEntry)];
    } // namespace

    void AssertBaseRevisionSupported() { NG_ASSERTF(LIMINE_BASE_REVISION_SUPPORTED, "not supported base revision"); }

    void FetchHhdmOffset() {
        volatile struct limine_hhdm_response *pResponse;
        pResponse = hhdmRequest.response;
        NG_ASSERT_NOT_NULL(pResponse);
        uptr offset = pResponse->offset;
        SetHhdmOffset(offset);
    }

    PhysAddr GetKernelPhysBase() {
        volatile struct limine_kernel_address_response *pResponse;
        pResponse = kernelAddressRequest.response;
        NG_ASSERT_NOT_NULL(pResponse);
        return pResponse->physical_base;
    }

    MemoryMap GetMemoryMap() {
        using Type = MemoryMapEntry::Type;

        volatile struct limine_memmap_response *pResponse;

        pResponse = memmapRequest.response;
        NG_ASSERT_NOT_NULL(pResponse);
        NG_ASSERT_NONZERO(pResponse->entry_count);
        NG_ASSERT_LTE(pResponse->entry_count, static_cast<u64>(MEMMAP_ENTRIES_MAX));

        for (size_t i = 0; i < pResponse->entry_count; ++i) {
            limine_memmap_entry *pLimineEntry = pResponse->entries[i];
            NG_ASSERT_NOT_NULL(pLimineEntry);

            PhysAddr      base = pLimineEntry->base;
            size_t        len  = pLimineEntry->length;
            PhysAddrRange range(base, len);

            Type type;
            switch (pLimineEntry->type) {
            case LIMINE_MEMMAP_USABLE:
                type = Type::Usable;
                break;
            case LIMINE_MEMMAP_KERNEL_AND_MODULES:
                type = Type::Kernel;
                break;
            case LIMINE_MEMMAP_BOOTLOADER_RECLAIMABLE:
                type = Type::Bootloader;
                break;
            case LIMINE_MEMMAP_FRAMEBUFFER:
                type = Type::Framebuffer;
                break;
            case LIMINE_MEMMAP_RESERVED:
            case LIMINE_MEMMAP_ACPI_NVS:
            case LIMINE_MEMMAP_BAD_MEMORY:
                type = Type::Reserved;
                break;
            default:
                type = Type::Unknown;
                break;
            }

            new (s_entriesStorage + (i * sizeof(MemoryMapEntry))) MemoryMapEntry(range, type);
        }

        MemoryMap map(reinterpret_cast<MemoryMapEntry *>(s_entriesStorage), pResponse->entry_count);
        return map;
    }

}}} // namespace ng::kern::limine
