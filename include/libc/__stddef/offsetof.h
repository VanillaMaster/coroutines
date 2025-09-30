#ifndef __LIBC_STDDEF_OFFSETOF_H
#define __LIBC_STDDEF_OFFSETOF_H

#define offsetof(t, d) __builtin_offsetof(t, d)

#endif