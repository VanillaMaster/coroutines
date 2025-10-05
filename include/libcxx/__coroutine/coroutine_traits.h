#ifndef __LIBCPP_COROUTINE_COROUTINE_TRAITS_H
#define __LIBCPP_COROUTINE_COROUTINE_TRAITS_H

namespace std {

    template<class R, class... Args>
    struct coroutine_traits {};

    template<class R, class... Args>
    requires requires { typename R::promise_type; }
    struct coroutine_traits <R, Args...> {
        using promise_type = R::promise_type;
    };

}

#endif