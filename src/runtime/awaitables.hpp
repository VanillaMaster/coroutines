#pragma once
#include <assert.h>
#include "def.hpp"

bool runtime::suspend_never::await_ready() const noexcept {
    return true;
}

void runtime::suspend_never::await_suspend(runtime::task task) const noexcept {
    assert(false);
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