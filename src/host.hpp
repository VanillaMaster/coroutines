#pragma once

extern "C" {
    __attribute__((import_name("log")))
    void __log(const char* str);
}