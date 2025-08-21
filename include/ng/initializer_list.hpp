/**
 * Project:  Senni
 * File:     initializer_list.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/types.hpp>

namespace std {

    /**
     * @brief Initializer list
     *
     * @tparam T Element
     */
    template <class T>
    class initializer_list {
        constexpr initializer_list() : m_start(nullptr), m_size(0) {}
        constexpr initializer_list(const T *_b, size_t _s) : m_start(_b), m_size(_s) {}

      public:
        constexpr const T *begin() const { return m_start; }
        constexpr const T *end() const { return m_start + m_size; }

        constexpr size_t size() const { return m_size; }

      private:
        const T *m_start;
        size_t   m_size;
    };

} // namespace std
