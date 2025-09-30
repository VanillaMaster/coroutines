#include <coroutine>
#include <cstdlib>
#include <cassert>
#include "host.hpp"
#include "runtime.hpp"

void* operator new(std::size_t size) {
    return std::malloc(size);
}

void operator delete(void* ptr) noexcept {
    std::free(ptr);
}
void operator delete(void* ptr, std::size_t sz) noexcept {
    std::free(ptr);
}

void runtime::generic::control_block::add_ref() {
    __log("add_ref");
    this->refs++;
}

bool runtime::generic::control_block::release() {
    __log("release");
    if (--this->refs > 0) return false;
    delete this;
    return true;
}

runtime::generic::control_block::control_block(runtime::coroutine_state state) : state(state) {

}

template <typename R, typename Y>
std::suspend_always runtime::generic::promise<R, Y>::initial_suspend() noexcept {
    return {};
}

template <typename R, typename Y>
std::suspend_never runtime::generic::promise<R, Y>::final_suspend() noexcept {
    __log("final_suspend");
    return {};
}

template <typename R, typename Y>
runtime::generic::promise<R, Y>::promise() {
    this->control = new runtime::control_block<R, Y>(runtime::coroutine_state::pending);
}

template <typename R, typename Y>
runtime::generic::promise<R, Y>::~promise() {
    this->control->state = coroutine_state::detached;
    this->control->release();
    __log("~promise_base");
}

template <typename R, typename Y>
bool runtime::generic::coroutine<R, Y>::done() {
    return this->control->state == coroutine_state::detached || std::coroutine_handle<runtime::promise<R, Y>>::done();
}

template <typename R, typename Y>
runtime::generic::coroutine<R, Y>::coroutine(const runtime::generic::coroutine<R, Y>& handle) : std::coroutine_handle<runtime::promise<R, Y>>(handle) {
    assert(handle.control != nullptr);
    this->control = handle.control;
    this->control->add_ref();
}

template <typename R, typename Y>
runtime::generic::coroutine<R, Y>::coroutine(const std::coroutine_handle<runtime::promise<R, Y>>& handle) : std::coroutine_handle<runtime::promise<R, Y>>(handle) {
    runtime::promise<R, Y>& p = handle.promise();
    assert(p.control != nullptr);
    this->control = p.control;
    this->control->add_ref();
}

template <typename R, typename Y>
runtime::generic::coroutine<R, Y>::~coroutine() {
    __log("~coroutine_base");
    this->control->release();
}

template <typename R, typename Y>
template<typename r, typename y>
void runtime::generic::coroutine<R, Y>::await_suspend(std::coroutine_handle<runtime::promise<r, y>> h) {
    runtime::coroutine<r, y> handle(h);
}

namespace runtime {

    template <typename R, typename Y>
    coroutine<R, Y> promise<R, Y>::get_return_object() {
        return { coroutine<R, Y>::from_promise(*this) };
    }

    template <typename R>
    coroutine<R, void> promise<R, void>::get_return_object() {
        return { coroutine<R, void>::from_promise(*this) };
    }

    template <typename Y>
    coroutine<void, Y> promise<void, Y>::get_return_object() {
        return { coroutine<void, Y>::from_promise(*this) };
    }

    coroutine<void, void> promise<void, void>::get_return_object() {
        return { coroutine<void, void>::from_promise(*this) };
    }

    template <typename R, typename Y>
    void promise<R, Y>::return_value(R value) {
        this->control->rvalue = value;
        this->control->state = coroutine_state::ready;
    }
    
    template <typename R>
    void promise<R, void>::return_value(R value) {
        this->control->rvalue = value;
        this->control->state = coroutine_state::ready;
    }

    template <typename Y>
    void promise<void, Y>::return_void() {
        this->control->state = coroutine_state::ready;
    }

    void promise<void, void>::return_void() {
        this->control->state = coroutine_state::ready;
    }

    task::task(const task& handle) : std::coroutine_handle<>(handle) {
        assert(handle.control != nullptr);
        this->control = handle.control;
        this->control->add_ref();
    }

    template <typename R, typename Y>
    task::task(const runtime::generic::coroutine<R, Y>& handle) : std::coroutine_handle<>(handle) {
        assert(handle.control != nullptr);
        this->control = handle.control;
        this->control->add_ref();
    }

    template <typename R, typename Y>
    task::task(const std::coroutine_handle<promise<R, Y>>& handle) : std::coroutine_handle<runtime::promise<R, Y>>(handle) {
        runtime::promise<R, Y>& p = handle.promise();
        assert(p.control != nullptr);
        this->control = p.control;
        this->control->add_ref();
    }

    task::~task() {
        this->control->release();
    }

}

runtime::coroutine<const char*> bar() {
    __log("bar: step 1");
    co_await std::suspend_always {};
    __log("bar: step 2");
    co_await std::suspend_always {};
    __log("bar: step 3");
    co_return "str from bar";
}

runtime::coroutine<int> foo() {
    __log("foo: step 1");
    auto s = co_await bar();
    __log(s);
    co_await std::suspend_always {};
    __log("foo: step 2");
    co_await std::suspend_always {};
    __log("foo: step 3");
    co_return 0;
}

__attribute__((export_name("entry")))
void entry() {
    
    auto p = foo();

    while (!p.done()) {
        __log("tick");
        p.resume();
    }
    __log("done");
}