/**
 * Project:  Senni
 * File:     result.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

#include <ng/assert.hpp>
#include <ng/either.hpp>
#include <ng/move.hpp>
#include <ng/util.hpp>

namespace ng {

    /**
     * @brief Status codes
     *
     */
    enum {
        /**
         * @brief Success
         *
         */
        NG_SUCCESS = 0x00000000,
        /**
         * @brief Unknown error
         *
         */
        NG_UNKNOWN_ERROR = 0xE0000000,
        /**
         * @brief Not implemented
         *
         */
        NG_NOT_IMPLEMENTED = 0xE0000001,
        /**
         * @brief An invalid argument was provided
         *
         */
        NG_INVALID_ARGUMENT = 0xE0000002,
        /**
         * @brief Object is in an invalid state
         *
         */
        NG_INVALID_STATE = 0xE0000003,
        /**
         * @brief Not enough memory is available
         *
         */
        NG_OUT_OF_MEMORY = 0xE0000004,
        /**
         * @brief Internal error
         *
         */
        NG_INTERNAL_ERROR = 0xE0000005,
        /**
         * @brief Not found
         *
         */
        NG_NOT_FOUND = 0xE0000006,
    };

    /**
     * @brief Status
     *
     */
    class [[nodiscard]] Status {
      public:
        Status() = delete;

        bool operator==(const Status &other) const { return m_code == other.m_code; }
        bool operator!=(const Status &other) const { return m_code != other.m_code; }
        bool operator<(const Status &other) const { return m_code < other.m_code; }
        bool operator>(const Status &other) const { return m_code > other.m_code; }
        bool operator<=(const Status &other) const { return m_code <= other.m_code; }
        bool operator>=(const Status &other) const { return m_code >= other.m_code; }

        bool operator==(const u32 &other) const { return m_code == other; }
        bool operator!=(const u32 &other) const { return m_code != other; }
        bool operator<(const u32 &other) const { return m_code < other; }
        bool operator>(const u32 &other) const { return m_code > other; }
        bool operator<=(const u32 &other) const { return m_code <= other; }
        bool operator>=(const u32 &other) const { return m_code >= other; }

        /**
         * @brief Success
         *
         * @return constexpr Status
         */
        constexpr static Status Success() { return Status(NG_SUCCESS); }
        /**
         * @brief Not implemented
         *
         * @return constexpr Status
         */
        constexpr static Status NotImplemented() { return Status(NG_NOT_IMPLEMENTED); }
        /**
         * @brief An invalid argument was provided
         *
         * @return constexpr Status
         */
        constexpr static Status InvalidArgument() { return Status(NG_INVALID_ARGUMENT); }
        /**
         * @brief Object is in an invalid state
         *
         * @return constexpr Status
         */
        constexpr static Status InvalidState() { return Status(NG_INVALID_STATE); }
        /**
         * @brief Not enough memory is available
         *
         * @return constexpr Status
         */
        constexpr static Status OutOfMemory() { return Status(NG_OUT_OF_MEMORY); }
        /**
         * @brief Internal error
         *
         * @return constexpr Status
         */
        constexpr static Status InternalError() { return Status(NG_INTERNAL_ERROR); }
        /**
         * @brief Not found
         *
         * @return constexpr Status
         */
        constexpr static Status NotFound() { return Status(NG_NOT_FOUND); }

        /**
         * @brief Get status
         *
         * @return Status
         */
        u32 GetCode() const { return m_code; }

        /**
         * @brief Check if status is success
         *
         * @return true
         * @return false
         */
        bool IsSuccess() const { return m_code == NG_SUCCESS; }

        /**
         * @brief Check if status is failure
         *
         * @return true
         * @return false
         */
        bool IsFailure() const { return !IsSuccess(); }

        /**
         * @brief Get status message
         *
         * @return const char*
         */
        const char *GetMessage() const {
            switch (m_code) {
                NG_ENUMSTRING(NG_SUCCESS)
                NG_ENUMSTRING(NG_UNKNOWN_ERROR)
                NG_ENUMSTRING(NG_NOT_IMPLEMENTED)
                NG_ENUMSTRING(NG_INVALID_ARGUMENT)
                NG_ENUMSTRING(NG_INVALID_STATE)
                NG_ENUMSTRING(NG_OUT_OF_MEMORY)
                NG_ENUMSTRING(NG_INTERNAL_ERROR)
                NG_ENUMSTRING(NG_NOT_FOUND)
                NG_ENUMSTRING_DEFAULT
            }
        }

      private:
        /**
         * @brief Construct a new Status object
         *
         * @param code Status
         */
        explicit constexpr Status(u32 code) : m_code(code) {}

        u32 m_code;
    };

    /**
     * @brief Contain a value or failure status
     *
     * @tparam T
     */
    template <typename T>
    class [[nodiscard]] Result {
      public:
        /**
         * @brief Construct success result with value
         *
         * @param value
         */
        constexpr Result(const T &value) : m_status(Status::Success()) { new (&m_data) T(value); }

        /**
         * @brief Construct success result with value
         *
         * @param value
         */
        constexpr Result(T &&value) : m_status(Status::Success()) { new (&m_data) T(forward(value)); }

        /**
         * @brief Construct a new Result from failure status
         *
         * @param status
         * @return constexpr Result
         */
        constexpr static Result FromStatus(const Status &status) { return Result(status); }

        /**
         * @brief Construct a new Result from failure status
         *
         * @param status Failure status
         */
        template <typename U = T, typename = enable_if_t<!is_same_v<U, void>>>
        constexpr Result(const Status &status) : m_status(status) {
            NG_DEBUG_ASSERT(status.IsFailure())
        }

        constexpr Result(Result &&other) : m_status(other.m_status) {
            if (other.IsSuccess()) {
                new (&m_data) T(move(other.GetUnchecked()));
            }
        }
        constexpr Result(const Result &other) : m_status(other.m_status) {
            if (other.IsSuccess()) {
                new (&m_data) T(other.GetUnchecked());
            }
        }

        constexpr ~Result() {
            if (IsSuccess()) {
                GetUnchecked().~T();
            }
        }

        constexpr bool operator==(const Result<T> &other) const {
            if (m_status != other.m_status) {
                return false;
            }
            if (IsFailure()) {
                return true;
            }
            return GetUnchecked() == other.GetUnchecked();
        }
        constexpr bool operator!=(const Result<T> &other) const { return !(*this == other); }

        /**
         * @brief Check if Result is failure
         *
         * @return true result is failure
         * @return false result is success
         */
        bool IsFailure() const { return m_status.IsFailure(); }

        /**
         * @brief Check if Result is success
         *
         * @return true result is success
         * @return false result is failure
         */
        bool IsSuccess() const { return m_status.IsSuccess(); }

        /**
         * @brief Get the status.
         *
         * @return const Status&
         */
        const Status &GetStatus() const { return m_status; }

        /**
         * @brief Get value. If Result is failure, panics.
         *
         * @return T&
         */
        T &Get() {
            AssertForGet();
            return GetUnchecked();
        }

        /**
         * @brief Get const value. If Result is failure, panics.
         *
         * @return const T&
         */
        const T &Get() const {
            AssertForGet();
            return GetUnchecked();
        }

        /**
         * @brief Get value.
         *
         * @return T&
         */
        T &GetUnchecked() { return reinterpret_cast<T &>(m_data); }

        /**
         * @brief Move value. If Result is failure, panics.
         *
         * @return T&&
         */
        T &&Take() {
            AssertForGet();
            return TakeUnchecked();
        }

        /**
         * @brief Move value.
         *
         * @return T&&
         */
        T &&TakeUnchecked() { return reinterpret_cast<T &&>(m_data); }

        /**
         * @brief Get const value.
         *
         * @return const T&
         */
        const T &GetUnchecked() const { return reinterpret_cast<const T &>(m_data); }

      private:
        void AssertForGet() const { NG_ASSERTF(IsSuccess(), "called Get() on failure: %s (0x%08x)", m_status.GetMessage(), m_status.GetCode()); }

        Status m_status;
        alignas(T) u8 m_data[sizeof(T)] = {};
    };

    /**
     * @brief Result with no value
     *
     * @tparam T
     */
    template <>
    class [[nodiscard]] Result<void> {
      public:
        /**
         * @brief Construct a successful result with no value
         *
         * @return Result<void>
         */
        constexpr static Result<void> Success() { return Result<void>(Status::Success()); }

        /**
         * @brief Construct a new Result from failure status
         *
         */
        constexpr Result(const Status &status) : m_status(status) { NG_DEBUG_ASSERT(status.IsFailure()); }

        bool operator==(const Result<void> &other) const { return m_status == other.m_status; }
        bool operator!=(const Result<void> &other) const { return m_status != other.m_status; }

        /**
         * @brief Construct a new Result from failure status
         *
         * @param status
         * @return constexpr Result
         */
        constexpr static Result FromStatus(const Status &status) { return Result(status); }

        /**
         * @brief Check if Result is failure
         *
         * @return true result is failure
         * @return false result is success
         */
        bool IsFailure() const { return m_status.IsFailure(); }

        /**
         * @brief Check if Result is success
         *
         * @return true result is success
         * @return false result is failure
         */
        bool IsSuccess() const { return m_status.IsSuccess(); }

        /**
         * @brief Get the status
         *
         * @return const Status&
         */
        const Status &GetStatus() const { return m_status; }

      private:
        Status m_status;
    };

    /**
     * @brief Alias for Result<void>
     *
     */
    using VoidResult = Result<void>;

} // namespace ng

/**
 * @brief Compile-time check if expr is of type Result
 *
 */
#define NG_DETAIL_ASSERT_IS_RESULT_STATIC(expr) static_assert(::ng::is_specialization_v<::ng::decay_t<decltype(expr)>, ::ng::Result>)

/**
 * @brief Compile-time check if expr is of type Status
 *
 */
#define NG_DETAIL_ASSERT_IS_STATUS_STATIC(expr) static_assert(::ng::is_same_v<::ng::decay_t<decltype(expr)>, ::ng::Status>)

/**
 * @brief Check if Status is failure. If it is failure, return the Status. This macro also works with functions that return a Result.
 *
 */
#define NG_STATUS_RETURN(expr)                                                                                                                       \
    do {                                                                                                                                             \
        auto _status = (expr);                                                                                                                       \
        NG_DETAIL_ASSERT_IS_STATUS_STATIC(_status);                                                                                                  \
        if (_status.IsFailure())                                                                                                                     \
            return ::ng::move(_status);                                                                                                              \
    } while (0)

/**
 * @brief Assert that Status is success
 *
 */
#define NG_STATUS_ASSERT(expr)                                                                                                                       \
    do {                                                                                                                                             \
        auto _status = (expr);                                                                                                                       \
        NG_DETAIL_ASSERT_IS_STATUS_STATIC(_status);                                                                                                  \
        NG_ASSERTF((_status).IsSuccess(), "assertion failed: \"%s\" is %s (0x%08x)", #expr, _status.GetMessage(), _status.GetCode());                \
    } while (0)

/**
 * @brief Check if Result is failure. If failure, return it.
 *
 */
#define NG_RESULT_RETURN(expr)                                                                                                                       \
    do {                                                                                                                                             \
        auto &&_result = (expr);                                                                                                                     \
        NG_DETAIL_ASSERT_IS_RESULT_STATIC(_result);                                                                                                  \
        ::ng::Status _status = (_result).GetStatus();                                                                                                \
        if (_status.IsFailure())                                                                                                                     \
            return _status;                                                                                                                          \
    } while (0)

/**
 * @brief Get value from Result, or return Status
 *
 */
#define NG_RESULT_GET_OR_RETURN(expr)                                                                                                                \
    ({                                                                                                                                               \
        auto &&_result1 = (expr);                                                                                                                    \
        NG_RESULT_RETURN(_result1);                                                                                                                  \
        _result1.Take();                                                                                                                             \
    })

/**
 * @brief Assert that Result is success
 *
 */
#define NG_RESULT_ASSERT(expr)                                                                                                                       \
    do {                                                                                                                                             \
        auto &&_result1 = (expr);                                                                                                                    \
        NG_DETAIL_ASSERT_IS_RESULT_STATIC(_result1);                                                                                                 \
        ::ng::Status _status = _result1.GetStatus();                                                                                                 \
        NG_ASSERTF((_status).IsSuccess(), "assertion failed: \"%s\" is %s (0x%08x)", #expr, _status.GetMessage(), _status.GetCode());                \
    } while (0)

/**
 * @brief Assert that Result is success, and produce value
 *
 */
#define NG_RESULT_GET_OR_ASSERT(expr)                                                                                                                \
    ({                                                                                                                                               \
        auto &&_result2 = (expr);                                                                                                                    \
        NG_DETAIL_ASSERT_IS_RESULT_STATIC(_result2);                                                                                                 \
        ::ng::Status _status = _result2.GetStatus();                                                                                                 \
        NG_ASSERTF((_status).IsSuccess(), "assertion failed: \"%s\" is %s (0x%08x)", #expr, _status.GetMessage(), _status.GetCode());                \
        _result2.Take();                                                                                                                             \
    })
