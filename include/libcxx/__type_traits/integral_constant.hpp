#ifndef __LIBCPP_TYPE_TRAITS_INTEGRAL_CONSTANT_HPP
#define __LIBCPP_TYPE_TRAITS_INTEGRAL_CONSTANT_HPP

namespace std {

    template <class T, T v>
    struct integral_constant {
        static inline constexpr const T value = v;
        using value_type = T;
        using type = integral_constant;
        constexpr operator value_type() const noexcept { return value; }
        constexpr value_type operator()() const noexcept { return value; }
    };

    using true_type = integral_constant<bool, true>;
    using false_type = integral_constant<bool, false>;

    template <bool b>
    using bool_constant = integral_constant<bool, b>;

}

#endif