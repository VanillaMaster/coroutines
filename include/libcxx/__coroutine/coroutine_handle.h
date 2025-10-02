#ifndef __LIBCPP_COROUTINE_COROUTINE_HANDLE_H
#define __LIBCPP_COROUTINE_COROUTINE_HANDLE_H

#include <__cstddef/nullptr_t.h>

namespace std {

    template <class Promise = void>
    struct coroutine_handle;

    template <>
    struct coroutine_handle<void> {
        static constexpr coroutine_handle from_address(void * address) noexcept {
            coroutine_handle coro;
            coro.handle = address;
            return coro;
        }

        coroutine_handle& operator=(nullptr_t) noexcept {
            this->handle = nullptr;
            return *this;
        }

        constexpr explicit operator bool() const noexcept {
            return this->handle != nullptr;
        }

        bool done() const {
            return __builtin_coro_done(this->handle);
        }

        void operator()() const {
            this->resume();
        }

        void resume() const {
            __builtin_coro_resume(this->handle);
        }

        void destroy() const {
            __builtin_coro_destroy(this->handle);
        }

        constexpr void* address() const noexcept {
            return this->handle;
        }

        void* handle = nullptr;
    };

    template <class Promise>
    struct coroutine_handle {
        static coroutine_handle from_promise(Promise& p) {
            // TODO:
            // - use addressof instead of '&' operator
            // - utilize remove_cv_t to obtain raw promise
            coroutine_handle coro;
            coro.handle = __builtin_coro_promise(&p, alignof(Promise), true);
            return coro;
        }

        static constexpr coroutine_handle from_address(void * address) noexcept {
            coroutine_handle coro;
            coro.handle = address;
            return coro;
        }

        coroutine_handle& operator=(nullptr_t) noexcept {
            this->handle = nullptr;
            return *this;
        }
        
        constexpr operator coroutine_handle<>() const noexcept {
            return coroutine_handle<>::from_address(this->handle);
        }

        constexpr explicit operator bool() const noexcept {
            return this->handle != nullptr;
        }

        bool done() const {
            return __builtin_coro_done(this->handle);
        }

        void operator()() const {
            this->resume();
        }

        void resume() const {
            __builtin_coro_resume(this->handle);
        }

        void destroy() const {
            __builtin_coro_destroy(this->handle);
        }

        Promise& promise() const {
            return *static_cast<Promise*>(__builtin_coro_promise(this->handle, alignof(Promise), false));
        };

        constexpr void* address() const noexcept {
            return this->handle;
        }
        
        void* handle = nullptr;
    };

}

#endif