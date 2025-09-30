typedef __INT64_TYPE__ int64_t;
typedef __INT32_TYPE__ int32_t;
typedef __INT16_TYPE__ int16_t;
typedef __INT8_TYPE__  int8_t;

typedef __UINT64_TYPE__ uint64_t;
typedef __UINT32_TYPE__ uint32_t;
typedef __UINT16_TYPE__ uint16_t;
typedef __UINT8_TYPE__  uint8_t;

typedef __INTPTR_TYPE__ intptr_t;
typedef __UINTPTR_TYPE__ uintptr_t;

#define INT64_C(v) __INT64_C(v)
#define UINT64_C(v) __UINT64_C(v)

#define INT32_C(v) __INT32_C(v)
#define UINT32_C(v) __UINT32_C(v)

#define INT16_C(v) __INT16_C(v)
#define UINT16_C(v) __UINT16_C(v)

#define INT8_C(v) __INT8_C(v)
#define UINT8_C(v) __UINT8_C(v)

#define INT64_MAX INT64_C(0x7fffffffffffffff)
#define INT32_MAX INT32_C(0x7fffffff)
#define INT16_MAX INT16_C(0x7fff)
#define INT8_MAX  INT8_C(0x7f)

#define UINT64_MAX UINT64_C(0xffffffffffffffff)
#define UINT32_MAX UINT32_C(0xffffffff)
#define UINT16_MAX UINT16_C(0xffff)
#define UINT8_MAX  UINT8_C(0xff)

#define INT64_MIN (-1-INT64_C(0x7fffffffffffffff))
#define INT32_MIN (-1-INT32_C(0x7fffffff))
#define INT16_MIN (-1-INT16_C(0x7fff))
#define INT8_MIN  (-1-INT8_C(0x7f))

#define INTPTR_MIN (-__INTPTR_MAX__-1)
#define INTPTR_MAX __INTPTR_MAX__
#define UINTPTR_MAX __UINTPTR_MAX__