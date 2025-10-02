#ifndef __LIBCPP_TYPE_TRAITS_ENABLE_IF_H
#define __LIBCPP_TYPE_TRAITS_ENABLE_IF_H

namespace std {

    template <bool, class T = void>
    struct enable_if {};

    template <class T>
    struct enable_if<true, T> {
        typedef T type;
    };

    template<bool B, class T = void >
    using enable_if_t = typename enable_if<B, T>::type;

}

#endif