#ifndef __LIBC_STDDEF_MAX_ALIGN_T_H
#define __LIBC_STDDEF_MAX_ALIGN_T_H

typedef struct {
    __attribute__((__aligned__(__alignof__(long long))))
    long long __ll;
    __attribute__((__aligned__(__alignof__(long double))))
    long double __ld;
} max_align_t;

#endif