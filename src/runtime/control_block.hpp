#pragma once
#include "def.hpp"

void runtime::abstract::control_block::add_ref() {
    this->refs++;
}

bool runtime::abstract::control_block::release() {
    if (--this->refs > 0) return false;
    delete this;
    return true;
}

runtime::abstract::control_block::control_block(runtime::coroutine_state state) : state(state) {}