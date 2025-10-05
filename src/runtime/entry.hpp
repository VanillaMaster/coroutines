#pragma once
#include <cstddef>
#include <cstdlib>
#include "def.hpp"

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

extern "C" void __wasm_call_ctors();

extern runtime::coroutine<void> main();

extern "C" {
    __attribute__((export_name("_start")))
    void _start() {
        __wasm_call_ctors();
        main();
    }
}
