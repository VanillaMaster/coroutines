#pragma once
#include "def.hpp"
#include <cstddef>
#include <utility>

static runtime::queue __queues[2];

static runtime::queue* pending_queue = &__queues[0];
static runtime::queue* ready_queue = &__queues[1];

void runtime::scheduler::queue_tasks(runtime::queueable_task* nodes) {
    pending_queue->push(nodes);
}

std::size_t runtime::scheduler::tick(std::size_t max) {
    if (ready_queue->empty()) std::swap(ready_queue, pending_queue);
    std::size_t done = 0;
    runtime::queueable_task* task = nullptr;
    while (done < max && ((task = static_cast<runtime::queueable_task*>(ready_queue->pop())) != nullptr)) {
        if (!task->done()) task->resume();
        delete task;
        done++;
    }
    return done;
}