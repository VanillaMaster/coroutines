#ifndef __LIBCPP_UTILITY_MOVE_H
#define __LIBCPP_UTILITY_MOVE_H

#include <__type_traits/remove_reference.h>

namespace std {

    template <class T>
    inline constexpr typename std::remove_reference_t<T>&& move(T&& t) noexcept {
        return static_cast<std::remove_reference_t<T>&&>(t);
    }

}

#endif