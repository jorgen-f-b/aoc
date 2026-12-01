#ifndef BASE_H
#define BASE_H

#include <inttypes.h>
#include <stdbool.h>
#include <limits.h>

#define cast(T) (T)

typedef unsigned int uint;

typedef int8_t i8;
typedef uint8_t u8;

#define I8_MIN INT8_MIN
#define I8_MAX INT8_MAX
#define U8_MIN 0
#define U8_MAX UINT8_MAX

typedef int16_t i16;
typedef uint16_t u16;

#define I16_MIN INT16_MIN
#define I16_MAX INT16_MAX
#define U16_MIN 0
#define U16_MAX UINT16_MAX

typedef int32_t i32;
typedef uint32_t u32;

#define I32_MIN INT32_MIN
#define I32_MAX INT32_MAX
#define U32_MIN 0
#define U32_MAX UINT32_MAX

typedef int64_t i64;
typedef uint64_t u64;

#define I64_MIN INT64_MIN
#define I64_MAX INT64_MAX
#define U64_MIN 0
#define U64_MAX UINT64_MAX

#endif // BASE_H
