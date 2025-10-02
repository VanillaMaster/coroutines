#include "runtime.hpp"
#include <cstddef>
#include <utility>

runtime::queue::queue() : runtime::queueable(nullptr) {}

void runtime::queue::push(runtime::queueable* list) {
    if (list != nullptr) {
        runtime::queueable* const head = this->tail;
        this->tail = list;
        do {
            runtime::queueable* const node = list;
            list = list->next;
            node->next = head->next;
            head->next = node;
        } while (list != nullptr);
    }
}
runtime::queueable* runtime::queue::pop() {
    runtime::queueable* const next = this->next;
    if (next != nullptr && (this->next = next->next) == nullptr) this->tail = this;
    return next;
}

bool runtime::queue::empty() {
    return this->next == nullptr;
}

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
    while (done < max && (task = static_cast<runtime::queueable_task*>(ready_queue->pop()))) {
        if (!task->done()) task->resume();
        delete task;
        done++;
    }
    return done;
}