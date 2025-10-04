module;
#include <coroutine>
#include <assert.h>
module runtime:task;
import :def;

runtime::task::task(const runtime::task& handle) : std::coroutine_handle<>(handle) {
    assert(handle.control != nullptr);
    this->control = handle.control;
    this->control->add_ref();
}

template <typename R, typename Y>
runtime::task::task(const runtime::abstract::coroutine<R, Y>& handle) : std::coroutine_handle<>(handle) {
    assert(handle.control != nullptr);
    this->control = handle.control;
    this->control->add_ref();
}

template <typename R, typename Y>
runtime::task::task(const std::coroutine_handle<runtime::promise<R, Y>>& handle) : std::coroutine_handle<>(handle) {
    runtime::promise<R, Y>& p = handle.promise();
    assert(p.control != nullptr);
    this->control = p.control;
    this->control->add_ref();
}

runtime::task::~task() {
    this->control->release();
}

bool runtime::task::done() {
    return this->control->state == coroutine_state::detached || std::coroutine_handle<>::done();
}