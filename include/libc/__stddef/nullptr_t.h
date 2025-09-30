#ifndef __LIBC_STDDEF_NULLPTR_T_H
#define __LIBC_STDDEF_NULLPTR_T_H

#if !defined(__cplusplus) && defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L

typedef typeof(nullptr) nullptr_t;

#endif

#endif