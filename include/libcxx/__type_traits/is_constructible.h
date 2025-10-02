#ifndef __LIBCPP_TYPE_TRAITS_IS_CONSTRUCTIBLE_H
#define __LIBCPP_TYPE_TRAITS_IS_CONSTRUCTIBLE_H

#include <__type_traits/integral_constant.h>
#include <__type_traits/add_reference.h>

namespace std {

    template<class T, class... Args>
    inline constexpr bool is_constructible_v = __is_constructible(T, Args...);

    template<class T, class... Args>
    struct is_constructible : bool_constant<is_constructible_v<T, Args...>> {};

    template <class T>
    inline constexpr bool is_move_constructible_v = __is_constructible(T, std::add_rvalue_reference_t<T>);

    template <class T>
    struct is_move_constructible : bool_constant<is_move_constructible_v<T>> {};
    
}

#endif