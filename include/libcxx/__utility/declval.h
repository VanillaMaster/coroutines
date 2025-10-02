#ifndef __LIBCPP_UTILITY_DECLVAL_H
#define __LIBCPP_UTILITY_DECLVAL_H

#include <__type_traits/add_reference.h>

namespace std {

    template<typename T>
    typename std::add_rvalue_reference_t<T> declval() noexcept {
        static_assert(false, "declval not allowed in an evaluated context");
    }

}

#endif