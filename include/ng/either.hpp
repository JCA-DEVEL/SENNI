/**
 * Project:  Senni
 * File:     either.hpp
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

    namespace detail {
        enum class EitherState : u8 { Uninitialized, First, Second };
    } // namespace detail

    /**
     * @brief Tagged union. Contain either T1 or T2
     *
     * @tparam T1 First type
     * @tparam T2 Second type
     */
    template <typename T1, typename T2>
    class Either {
      public:
        static_assert(!is_same_v<T1, T2>);

        Either();
        ~Either();

        Either(const Either<T1, T2> &other);
        Either(Either<T1, T2> &&other);

        Either<T1, T2> &operator=(const Either<T1, T2> &other);
        Either<T1, T2> &operator=(Either<T1, T2> &&other);

        Either(const T1 &value);
        Either(const T2 &value);

        Either(T1 &&value);
        Either(T2 &&value);

        /**
         * @brief Check if the content is of type T
         *
         * @tparam T Type
         * @return true content is T
         * @return false content is not T
         */
        template <typename T>
        bool Is() const;

        /**
         * @brief Set value
         *
         * @tparam T Type. Must be T1 or T2
         * @param value Value
         */
        template <typename T>
        void Set(T &&value);

        /**
         * @brief Get value. If the content is not of type T, panics.
         *
         * @tparam T Type to get
         * @return T& Value
         */
        template <typename T>
        T &Get();

        /**
         * @brief Get value. If the content is not of type T, panics.
         *
         * @tparam T Type to get
         * @return const T& Value
         */
        template <typename T>
        const T &Get() const;

        /**
         * @brief Get value without runtime type check.
         *
         * @tparam T Type to get
         * @return T& Value
         */
        template <typename T>
        T &GetUnchecked();

        /**
         * @brief Get value without runtime type check.
         *
         * @tparam T Type to get
         * @return const T& Value
         */
        template <typename T>
        const T &GetUnchecked() const;

      private:
        static constexpr size_t m_align    = math::Max(alignof(T1), alignof(T2));
        static constexpr size_t m_size     = math::Max(sizeof(T1), sizeof(T2));
        detail::EitherState     m_state    = detail::EitherState::Uninitialized;
        alignas(m_align) u8 m_data[m_size] = {};

        /**
         * @brief Clear content and call destructor
         *
         */
        void Clear();
    };

    template <typename T1, typename T2>
    Either<T1, T2>::Either() = default;

    template <typename T1, typename T2>
    Either<T1, T2>::~Either() {
        Clear();
    }

    template <typename T1, typename T2>
    Either<T1, T2>::Either(const Either<T1, T2> &other) {
        if (other.Is<T1>()) {
            Set(other.Get<T1>());
        } else {
            Set(other.Get<T2>());
        }
    }

    template <typename T1, typename T2>
    Either<T1, T2>::Either(Either<T1, T2> &&other) {
        if (other.Is<T1>()) {
            Set(forward(other.Get<T1>()));
        } else {
            Set(forward(other.Get<T2>()));
        }
    }

    template <typename T1, typename T2>
    Either<T1, T2> &Either<T1, T2>::operator=(const Either<T1, T2> &other) {
        if (this == &other) {
            return *this;
        }
        if (other.Is<T1>()) {
            Set(other.Get<T1>());
        } else {
            Set(other.Get<T2>());
        }
        return *this;
    }

    template <typename T1, typename T2>
    Either<T1, T2> &Either<T1, T2>::operator=(Either<T1, T2> &&other) {
        if (this == &other) {
            return *this;
        }
        if (other.Is<T1>()) {
            Set(forward(other.Get<T1>()));
        } else {
            Set(forward(other.Get<T2>()));
        }
        return *this;
    }

    template <typename T1, typename T2>
    Either<T1, T2>::Either(const T1 &value) {
        Set(value);
    }

    template <typename T1, typename T2>
    Either<T1, T2>::Either(const T2 &value) {
        Set(value);
    }

    template <typename T1, typename T2>
    Either<T1, T2>::Either(T1 &&value) {
        Set(forward(value));
    }

    template <typename T1, typename T2>
    Either<T1, T2>::Either(T2 &&value) {
        Set(forward(value));
    }

    template <typename T1, typename T2>
    template <typename T>
    bool Either<T1, T2>::Is() const {
        static_assert(is_same_v<T, T1> || is_same_v<T, T2>);
        if constexpr (is_same_v<T, T1>) {
            return m_state == detail::EitherState::First;
        } else {
            return m_state == detail::EitherState::Second;
        }
    }

    template <typename T1, typename T2>
    template <typename T>
    void Either<T1, T2>::Set(T &&value) {
        static_assert(is_same_v<T, T1> || is_same_v<T, T2>);
        Clear();
        if constexpr (is_same_v<T, T1>) {
            new (m_data) T1(forward(value));
            m_state = detail::EitherState::First;
        } else {
            new (m_data) T2(forward(value));
            m_state = detail::EitherState::Second;
        }
    }

    template <typename T1, typename T2>
    template <typename T>
    T &Either<T1, T2>::Get() {
        static_assert(is_same_v<T, T1> || is_same_v<T, T2>);
        if constexpr (is_same_v<T, T1>) {
            NG_ASSERT(m_state == detail::EitherState::First);
            return *reinterpret_cast<T1 *>(m_data);
        } else {
            NG_ASSERT(m_state == detail::EitherState::Second);
            return *reinterpret_cast<T2 *>(m_data);
        }
    }

    template <typename T1, typename T2>
    template <typename T>
    const T &Either<T1, T2>::Get() const {
        static_assert(is_same_v<T, T1> || is_same_v<T, T2>);
        if constexpr (is_same_v<T, T1>) {
            NG_ASSERT(m_state == detail::EitherState::First);
            return *reinterpret_cast<const T1 *>(m_data);
        } else {
            NG_ASSERT(m_state == detail::EitherState::Second);
            return *reinterpret_cast<const T2 *>(m_data);
        }
    }

    template <typename T1, typename T2>
    template <typename T>
    T &Either<T1, T2>::GetUnchecked() {
        static_assert(is_same_v<T, T1> || is_same_v<T, T2>);
        if constexpr (is_same_v<T, T1>) {
            return *reinterpret_cast<T1 *>(m_data);
        } else {
            return *reinterpret_cast<T2 *>(m_data);
        }
    }

    template <typename T1, typename T2>
    template <typename T>
    const T &Either<T1, T2>::GetUnchecked() const {
        static_assert(is_same_v<T, T1> || is_same_v<T, T2>);
        if constexpr (is_same_v<T, T1>) {
            return *reinterpret_cast<const T1 *>(m_data);
        } else {
            return *reinterpret_cast<const T2 *>(m_data);
        }
    }

    template <typename T1, typename T2>
    void Either<T1, T2>::Clear() {
        if (m_state == detail::EitherState::Uninitialized) {
            return;
        }
        if (Is<T1>()) {
            reinterpret_cast<T1 *>(m_data)->~T1();
        } else {
            reinterpret_cast<T2 *>(m_data)->~T2();
        }
        m_state = detail::EitherState::Uninitialized;
    }

} // namespace ng
