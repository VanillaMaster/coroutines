#ifndef __LIBCPP_COROUTINE_COROUTINE_TRAITS_HPP
#define __LIBCPP_COROUTINE_COROUTINE_TRAITS_HPP

#include <__type_traits/void_t.hpp>

namespace std {

    // TODO: consider using anonimus namespace for this
    template <class, class = void>
    struct __coroutine_traits_sfinae {};

    template <class R>
    struct __coroutine_traits_sfinae<R, void_t<typename R::promise_type>> {
        using promise_type = typename R::promise_type;
    };
    
    template <class R, class... Args>
    struct coroutine_traits : __coroutine_traits_sfinae<R> {};

}

#endif