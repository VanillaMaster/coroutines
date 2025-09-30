#ifndef __LIBC_ASSERT_H
#define __LIBC_ASSERT_H

#ifdef NDEBUG
#define assert(x) ((void)0)
#else
#define assert(x) do { if (!(x)) __builtin_debugtrap(); } while (0)
#endif

#endif