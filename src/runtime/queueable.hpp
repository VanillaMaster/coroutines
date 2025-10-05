#pragma once
#include "def.hpp"

runtime::queueable::queueable(queueable* next) : next(next) {};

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