/**
 * Project:  Senni
 * File:     kern_memorymap.cpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#include "kern_memorymap.hpp"
#include "kern_limine.hpp"

namespace ng { namespace kern {

    namespace {
        MemoryMap s_memoryMap;
    } // namespace

    size_t MemoryMap::TotalUsableMemory() const {
        size_t usable = 0;
        for (const auto &entry : *this) {
            if (entry.GetType() == MemoryMapEntry::Type::Usable) {
                usable += entry.Size();
            }
        }
        return usable;
    }

    MemoryMap &GetMemoryMap() {
        if (s_memoryMap.IsNull()) {
            s_memoryMap = limine::GetMemoryMap();
        }
        return s_memoryMap;
    }

}} // namespace ng::kern
