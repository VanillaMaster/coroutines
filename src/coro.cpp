#include <coroutine>
#include <cstddef>
#include <cstdlib>
#include <cassert>
#include "host.hpp"
#include "runtime.hpp"

void* operator new(std::size_t size) {
    // __log("new");
    return std::malloc(size);
}

void operator delete(void* ptr) noexcept {
    // __log("delete");
    std::free(ptr);
}
void operator delete(void* ptr, std::size_t sz) noexcept {
    // __log("delete");
    std::free(ptr);
}

void runtime::abstract::control_block::add_ref() {
    this->refs++;
}

bool runtime::abstract::control_block::release() {
    if (--this->refs > 0) return false;
    delete this;
    return true;
}

runtime::queueable::queueable(queueable* next) : next(next) {};

bool runtime::suspend_never::await_ready() const noexcept {
    return true;
}

void runtime::suspend_never::await_suspend(runtime::task task) const noexcept {

}

void runtime::suspend_never::await_resume() const noexcept {

}

bool runtime::suspend_always::await_ready() const noexcept {
    return false;
}

void runtime::suspend_always::await_suspend(runtime::task task) const noexcept {
    scheduler::queue_tasks(new runtime::queueable_task(nullptr, task));
}

void runtime::suspend_always::await_resume() const noexcept {

}

runtime::abstract::control_block::control_block(runtime::coroutine_state state) : state(state) {}

template <typename R, typename Y>
runtime::suspend_always runtime::abstract::promise<R, Y>::initial_suspend() noexcept {
    return {};
}

template <typename R, typename Y>
runtime::suspend_never runtime::abstract::promise<R, Y>::final_suspend() noexcept {
    scheduler::queue_tasks(this->control->children);
    this->control->children = nullptr;
    return {};
}

template <typename R, typename Y>
runtime::abstract::promise<R, Y>::promise() {
    this->control = new runtime::control_block<R, Y>(runtime::coroutine_state::pending);
}

template <typename R, typename Y>
runtime::abstract::promise<R, Y>::~promise() {
    this->control->state = coroutine_state::detached;
    this->control->release();
}

template <typename R, typename Y>
bool runtime::abstract::coroutine<R, Y>::done() {
    return this->control->state == coroutine_state::detached || std::coroutine_handle<runtime::promise<R, Y>>::done();
}

template <typename R, typename Y>
runtime::abstract::coroutine<R, Y>::coroutine(const runtime::abstract::coroutine<R, Y>& handle) : std::coroutine_handle<runtime::promise<R, Y>>(handle) {
    assert(handle.control != nullptr);
    this->control = handle.control;
    this->control->add_ref();
}

template <typename R, typename Y>
runtime::abstract::coroutine<R, Y>::coroutine(const std::coroutine_handle<runtime::promise<R, Y>>& handle) : std::coroutine_handle<runtime::promise<R, Y>>(handle) {
    runtime::promise<R, Y>& p = handle.promise();
    assert(p.control != nullptr);
    this->control = p.control;
    this->control->add_ref();
}

template <typename R, typename Y>
runtime::abstract::coroutine<R, Y>::~coroutine() {
    this->control->release();
}

template <typename R, typename Y>
bool runtime::abstract::coroutine<R, Y>::await_ready() {
    return this->control->state == runtime::coroutine_state::ready;
}

template <typename R, typename Y>
void runtime::abstract::coroutine<R, Y>::await_suspend(runtime::task task) {
    this->control->children = new queueable_task({this->control->children}, task);
}

template <typename R, typename Y>
R runtime::coroutine<R, Y>::await_resume() {
    return this->control->rvalue;
}

template <typename R>
R runtime::coroutine<R, void>::await_resume() {
    return this->control->rvalue;
}

template <typename Y>
void runtime::coroutine<void, Y>::await_resume() {
    
}

void runtime::coroutine<void, void>::await_resume() {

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
    task::task(const runtime::abstract::coroutine<R, Y>& handle) : std::coroutine_handle<>(handle) {
        assert(handle.control != nullptr);
        this->control = handle.control;
        this->control->add_ref();
    }

    template <typename R, typename Y>
    task::task(const std::coroutine_handle<promise<R, Y>>& handle) : std::coroutine_handle<>(handle) {
        runtime::promise<R, Y>& p = handle.promise();
        assert(p.control != nullptr);
        this->control = p.control;
        this->control->add_ref();
    }

    task::~task() {
        this->control->release();
    }

    bool task::done() {
        return this->control->state == coroutine_state::detached || std::coroutine_handle<>::done();
    }

}

runtime::coroutine<const char*> bar() {
    __log("bar: step 1");
    co_await runtime::suspend_always {};
    __log("bar: step 2");
    co_await runtime::suspend_always {};
    __log("bar: step 3");
    co_return "str from bar";
}

runtime::coroutine<int> main() {
    __log("foo: step 1");
    auto s = co_await bar();
    __log(s);
    co_await runtime::suspend_always {};
    __log("foo: step 2");
    co_await runtime::suspend_always {};
    __log("foo: step 3");
    co_return 0;
}

extern "C" void __wasm_call_ctors();

extern "C" {
    __attribute__((export_name("_start")))
    void _start() {
        __wasm_call_ctors();
        main();
    }
}