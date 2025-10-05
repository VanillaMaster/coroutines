#pragma once
#include "def.hpp"
#include "assert.h"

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