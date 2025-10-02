#ifndef __LIBCPP_TYPE_TRAITS_IS_ASSIGNABLE_H
#define __LIBCPP_TYPE_TRAITS_IS_ASSIGNABLE_H

#include <__type_traits/integral_constant.h>
#include <__type_traits/add_reference.h>

namespace std {
    
    template <class T, class U>
    inline constexpr bool is_assignable_v = __is_assignable(T, U);
    
    template <class T, class U>
    struct is_assignable : std::bool_constant<is_assignable_v<T, U>> {};

    template <class T>
    inline constexpr bool is_move_assignable_v = __is_assignable(std::add_lvalue_reference_t<T>, std::add_rvalue_reference_t<T>);

    template<class T>
    struct is_move_assignable : std::bool_constant<std::is_move_assignable_v<T>> {};

}

#endif