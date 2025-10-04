#include "runtime.hpp"

extern "C" {
    
    template <typename R, typename Y>
    runtime::suspend_always runtime::abstract::promise<R, Y>::initial_suspend() noexcept {
        return {};
    }
    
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
void runtime::promise<R, Y>::return_value(R value) {
    this->control->rvalue = value;
    this->control->state = coroutine_state::ready;
}

template <typename R>
void runtime::promise<R, void>::return_value(R value) {
    this->control->rvalue = value;
    this->control->state = coroutine_state::ready;
}

template <typename Y>
void runtime::promise<void, Y>::return_void() {
    this->control->state = coroutine_state::ready;
}

void runtime::promise<void, void>::return_void() {
    this->control->state = coroutine_state::ready;
}

template <typename R, typename Y>
runtime::coroutine<R, Y> runtime::promise<R, Y>::get_return_object() {
    return { coroutine<R, Y>::from_promise(*this) };
}

template <typename R>
runtime::coroutine<R, void> runtime::promise<R, void>::get_return_object() {
    return { coroutine<R, void>::from_promise(*this) };
}

template <typename Y>
runtime::coroutine<void, Y> runtime::promise<void, Y>::get_return_object() {
    return { coroutine<void, Y>::from_promise(*this) };
}

runtime::coroutine<void, void> runtime::promise<void, void>::get_return_object() {
    return { coroutine<void, void>::from_promise(*this) };
}