/**
 * Project:  Senni
 * File:     span.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/assert.hpp>
#include <ng/initializer_list.hpp>
#include <ng/math.hpp>
#include <ng/memory.hpp>
#include <ng/optional.hpp>
#include <ng/traits.hpp>
#include <ng/types.hpp>

namespace ng {

    /**
     * @brief Array with immutable dynamic size and bounded access
     *
     * @tparam T
     */
    template <typename T>
    struct Span {
      public:
        /**
         * @brief Construct a new Span object initialized to NULL
         *
         */
        Span() : m_first(nullptr), m_noItems(0) {}

        /**
         * @brief Construct a new Span object from a pointer and number of items
         *
         * @param first
         * @param noItems
         */
        Span(T *first, size_t noItems) : m_first(first), m_noItems(noItems) {}

        Span(std::initializer_list<T> list) : m_first(list.begin()), m_noItems(list.size()) {}

        /**
         * @brief Construct a new Span object from an array
         *
         * @tparam N
         */
        template <size_t N>
        Span(T (&arr)[N]) : m_first(arr), m_noItems(N) {}

        T *data() const { return m_first; }
        T *begin() const { return m_first; }
        T *end() const { return m_first + m_noItems; }

        /**
         * @brief Get the first item
         *
         * @return T *
         */
        operator T *() const { return m_first; }

        /**
         * @brief Get number of items
         *
         * @return size_t
         */
        size_t NumItems() const { return m_noItems; }

        /**
         * @brief Check if the span is NULL
         *
         * @return true
         * @return false
         */
        bool IsNull() const { return m_first == nullptr; }

        /**
         * @brief Check if the span is empty
         *
         * @return true
         * @return false
         */
        bool IsEmpty() const { return m_noItems == 0; }

        /**
         * @brief Check if the span is not empty
         *
         * @return true
         * @return false
         */
        bool HasValue() const { return !IsEmpty(); }

        /**
         * @brief Get an item
         *
         * @param index
         * @return T&
         */
        T &Get(size_t index) const {
            NG_ASSERT(index < m_noItems);
            return m_first[index];
        }

        /**
         * @brief Get an item, return empty if out of bounds
         *
         * @param index
         * @return Optional<T>
         */
        Optional<T> GetOptional(size_t index) const {
            if (index < m_noItems)
                return m_first[index];
            return Optional<T>::Empty();
        }

        T &First() const { return Get(0); }
        T &Last() const { return Get(m_noItems - 1); }

        /**
         * @brief Get an item
         *
         * @param index
         * @return T&
         */
        T &operator[](size_t index) const { return Get(index); }

        /**
         * @brief Get a subspan of the span
         *
         * @param index Start index
         * @param count Number of items
         * @return Span<T> Subspan, contain items from [index, index + count)
         */
        Span<T> Slice(size_t index, size_t count) const {
            NG_ASSERT(index + count <= m_noItems);
            return Span<T>(m_first + index, count);
        }

        /**
         * @brief Fill the span with a value. If value is integral and all bytes is same, will be optimized to memset.
         *
         * @param value
         */
        void Fill(T value) {
            if constexpr (is_integral_v<T>) {
                if (math::AllBytesSame(value)) {
                    memset(m_first, value, m_noItems * sizeof(T));
                    return;
                }
            }
            for (size_t i = 0; i < m_noItems; ++i)
                m_first[i] = value;
        }

        /**
         * @brief Zero-fill the span.
         *
         */
        void ZeroFill() { Fill(static_cast<T>(0)); }

        /**
         * @brief Check if all items are equal to value
         *
         * @param value Value
         * @return true
         * @return false
         */
        bool AllEqual(T value) const {
            for (size_t i = 0; i < m_noItems; ++i)
                if (m_first[i] != value)
                    return false;
            return true;
        }

        /**
         * @brief Check if two spans are equal
         *
         * @param other Other span
         * @return true
         * @return false
         */
        bool operator==(const Span<T> &other) const {
            if (m_noItems != other.m_noItems)
                return false;
            for (size_t i = 0; i < m_noItems; ++i)
                if (m_first[i] != other.m_first[i])
                    return false;
            return true;
        }

        /**
         * @brief Check if two spans are not equal
         *
         * @param other
         * @return true
         * @return false
         */
        bool operator!=(const Span<T> &other) const { return !(*this == other); }

      private:
        T     *m_first;
        size_t m_noItems;
    };

} // namespace ng
