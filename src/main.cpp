// #include "runtime.hpp"
#include "_runtime.hpp"

#include "host.hpp"

runtime::coroutine<const char*> bar() {
    __log("bar: step 1");
    co_await runtime::suspend_always {};
    __log("bar: step 2");
    co_await runtime::suspend_always {};
    __log("bar: step 3");
    co_return "str from bar";
}

runtime::coroutine<int> foo() {
    __log("foo: step 1");
    auto s = co_await bar();
    __log(s);
    co_await runtime::suspend_always {};
    __log("foo: step 2");
    co_await runtime::suspend_always {};
    __log("foo: step 3");
    co_return 0;
}

runtime::coroutine<void> main() {
    co_await foo();
}