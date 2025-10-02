#ifndef __LIBCPP_UTILITY_SWAP_H
#define __LIBCPP_UTILITY_SWAP_H

#include <__cstddef/size_t.h>
#include <__utility/move.h>
#include <__type_traits/is_constructible.h>
#include <__type_traits/is_assignable.h>

namespace std {

    template<class T>
    requires std::is_move_constructible_v<T> && std::is_move_assignable_v<T>
    inline void swap(T& x, T& y) {
        T t(std::move(x));
        x = std::move(y);
        y = std::move(t);
    }

}

#endif