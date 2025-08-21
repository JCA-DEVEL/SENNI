/**
 * Project:  Senni
 * File:     optional.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/assert.hpp>
#include <ng/math.hpp>
#include <ng/move.hpp>
#include <ng/traits.hpp>
#include <ng/types.hpp>

namespace ng {

    /**
     * @brief Optional value. May contain value of type T.
     *
     * @tparam T Value type
     */
    template <typename T>
    class Optional {
      public:
        /**
         * @brief Create empty Optional
         *
         * @return Optional<T>
         */
        static Optional<T> Empty() { return Optional<T>(); }

        Optional();
        ~Optional();

        Optional(const Optional<T> &other);
        Optional(Optional<T> &&other);

        Optional<T> &operator=(const Optional<T> &other);
        Optional<T> &operator=(Optional<T> &&other);

        Optional(const T &value);
        Optional(T &&value);

        bool operator==(const Optional<T> &other) const;
        bool operator!=(const Optional<T> &other) const;

        /**
         * @brief Check if Optional contains a value
         *
         * @return true Optional contains a value
         * @return false Optional is empty
         */
        bool HasValue() const;

        /**
         * @brief Check if Optional is empty
         *
         * @return true Optional is empty
         * @return false Optional contains a value
         */
        bool IsEmpty() const;

        /**
         * @brief Set contained value
         *
         * @param value Value to store
         */
        void Set(T &&value);

        /**
         * @brief Set contained value
         *
         * @param value Value to store
         */
        void Set(const T &value);

        /**
         * @brief Get contained value. Panics if empty.
         *
         * @return T& Reference to value
         */
        T &Get();

        /**
         * @brief Get contained value. Panics if empty.
         *
         * @return const T& Const reference to value
         */
        const T &Get() const;

        /**
         * @brief Get contained value without checking if empty
         *
         * @return T& Reference to value
         */
        T &GetUnchecked();

        /**
         * @brief Get contained value without checking if empty
         *
         * @return const T& Const reference to value
         */
        const T &GetUnchecked() const;

        /**
         * @brief Clear contained value
         *
         */
        void Clear();

      private:
        bool m_hasValue                 = false;
        alignas(T) u8 m_data[sizeof(T)] = {};
    };

    template <typename T>
    Optional<T>::Optional() = default;

    template <typename T>
    Optional<T>::~Optional() {
        Clear();
    }

    template <typename T>
    Optional<T>::Optional(const Optional<T> &other) {
        if (other.HasValue()) {
            Set(other.Get());
        }
    }

    template <typename T>
    Optional<T>::Optional(Optional<T> &&other) {
        if (other.HasValue()) {
            Set(forward(other.Get()));
        }
    }

    template <typename T>
    Optional<T> &Optional<T>::operator=(const Optional<T> &other) {
        if (this == &other) {
            return *this;
        }
        if (other.HasValue()) {
            Set(other.Get());
        } else {
            Clear();
        }
        return *this;
    }

    template <typename T>
    Optional<T> &Optional<T>::operator=(Optional<T> &&other) {
        if (this == &other) {
            return *this;
        }
        if (other.HasValue()) {
            Set(forward(other.Get()));
        } else {
            Clear();
        }
        return *this;
    }

    template <typename T>
    Optional<T>::Optional(const T &value) {
        Set(value);
    }

    template <typename T>
    Optional<T>::Optional(T &&value) {
        Set(forward(value));
    }

    template <typename T>
    bool Optional<T>::operator==(const Optional<T> &other) const {
        if (m_hasValue != other.m_hasValue) {
            return false;
        }
        if (!m_hasValue) {
            return true;
        }
        return GetUnchecked() == other.GetUnchecked();
    }

    template <typename T>
    bool Optional<T>::operator!=(const Optional<T> &other) const {
        return !(*this == other);
    }

    template <typename T>
    bool Optional<T>::HasValue() const {
        return m_hasValue;
    }

    template <typename T>
    bool Optional<T>::IsEmpty() const {
        return !m_hasValue;
    }

    template <typename T>
    void Optional<T>::Set(const T &value) {
        Clear();
        new (m_data) T(value);
        m_hasValue = true;
    }

    template <typename T>
    void Optional<T>::Set(T &&value) {
        Clear();
        new (m_data) T(forward(value));
        m_hasValue = true;
    }

    template <typename T>
    T &Optional<T>::Get() {
        if (!m_hasValue) {
            NG_PANIC("[Optional] have no value");
        }
        return GetUnchecked();
    }

    template <typename T>
    const T &Optional<T>::Get() const {
        if (!m_hasValue) {
            NG_PANIC("[Optional] have no value");
        }
        return GetUnchecked();
    }

    template <typename T>
    T &Optional<T>::GetUnchecked() {
        return *reinterpret_cast<T *>(m_data);
    }

    template <typename T>
    const T &Optional<T>::GetUnchecked() const {
        return *reinterpret_cast<const T *>(m_data);
    }

    template <typename T>
    void Optional<T>::Clear() {
        if (m_hasValue) {
            reinterpret_cast<T *>(m_data)->~T();
            m_hasValue = false;
        }
    }

} // namespace ng
