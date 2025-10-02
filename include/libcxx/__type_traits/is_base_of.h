#ifndef __LIBCPP_TYPE_TRAITS_IS_BASE_OF_H
#define __LIBCPP_TYPE_TRAITS_IS_BASE_OF_H

#include <__type_traits/integral_constant.h>

namespace std {

    template <class Base, class Derived>
    struct is_base_of : bool_constant<__is_base_of(Base, Derived)> {};

    template <class Base, class Derived>
    inline constexpr bool is_base_of_v = __is_base_of(Base, Derived);
    
}

#endif