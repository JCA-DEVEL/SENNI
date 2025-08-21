/**
 * Project:  Senni
 * File:     traits.hpp
 *
 * Copyright (C) 2025 JCA. All Rights Reserved.
 */
#pragma once

namespace ng {

    template <typename T>
    struct remove_reference {
        using type = T;
    };

    template <typename T>
    struct remove_reference<T &> {
        using type = T;
    };

    template <typename T>
    struct remove_reference<T &&> {
        using type = T;
    };

    template <typename T>
    struct remove_const {
        using type = T;
    };
    template <typename T>
    struct remove_const<const T> {
        using type = T;
    };

    template <typename T>
    using remove_const_t = typename remove_const<T>::type;

    template <typename T>
    struct remove_volatile {
        using type = T;
    };
    template <typename T>
    struct remove_volatile<volatile T> {
        using type = T;
    };

    template <typename T>
    using remove_volatile_t = typename remove_volatile<T>::type;

    struct true_type {
        static constexpr bool value = true;
    };
    struct false_type {
        static constexpr bool value = false;
    };

    template <typename T>
    using remove_reference_t = typename remove_reference<T>::type;

    template <typename T1, typename T2>
    struct is_same : false_type {};
    template <typename T>
    struct is_same<T, T> : true_type {};
    template <typename T1, typename T2>
    inline constexpr bool is_same_v = is_same<T1, T2>::value;

    template <bool B, typename T = void>
    struct enable_if {};
    template <typename T>
    struct enable_if<true, T> {
        using type = T;
    };
    template <bool B, typename T = void>
    using enable_if_t = typename enable_if<B, T>::type;

    template <typename T>
    struct is_integral {
        static constexpr bool value = requires(T t, T *p, void (*f)(T)) {
            t;
            f(0);
            p + t;
        };
    };
    template <typename T>
    inline constexpr bool is_integral_v = is_integral<T>::value;
    template <typename T>
    concept integral = is_integral_v<T>;

    template <typename, template <typename> typename>
    inline constexpr bool is_specialization_v = false;

    template <typename T, template <typename> typename Template>
    inline constexpr bool is_specialization_v<Template<T>, Template> = true;

    template <typename T>
    using remove_cv_t = remove_const_t<remove_volatile_t<T>>;

    template <typename T>
    struct decay {
        using type = remove_cv_t<remove_reference_t<T>>;
    };
    template <typename T>
    using decay_t = typename decay<T>::type;

} // namespace ng
