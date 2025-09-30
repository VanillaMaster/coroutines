#ifndef __LIBCPP_TYPE_TRAITS_IS_BASE_OF_HPP
#define __LIBCPP_TYPE_TRAITS_IS_BASE_OF_HPP

#include <__type_traits/integral_constant.hpp>

namespace std {

    template <class Base, class Derived>
    struct is_base_of : integral_constant<bool, __is_base_of(Base, Derived)> {};

    template <class Base, class Derived>
    inline constexpr bool is_base_of_v = __is_base_of(Base, Derived);
    
}

#endif