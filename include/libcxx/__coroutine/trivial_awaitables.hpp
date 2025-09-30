#ifndef __LIBCPP_COROUTINE_TRIVIAL_AWAITABLES_HPP
#define __LIBCPP_COROUTINE_TRIVIAL_AWAITABLES_HPP

#include <__coroutine/coroutine_handle.hpp>

namespace std {

    struct suspend_never {
        constexpr bool await_ready() const noexcept { return true; }
        constexpr void await_suspend(std::coroutine_handle<>) const noexcept {}
        constexpr void await_resume() const noexcept {}
    };

    struct suspend_always {
        constexpr bool await_ready() const noexcept { return false; }
        constexpr void await_suspend(std::coroutine_handle<>) const noexcept {}
        constexpr void await_resume() const noexcept {}
    };
    
}

#endif