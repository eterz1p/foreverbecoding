#ifndef BASE_DEP_H_
#define BASE_DEP_H_

#include <stdint.h>
#include <string.h>

// Base types
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;
typedef float    f32;
typedef double   f64;
typedef u8       b8;
typedef u16      b16;
typedef u32      b32;
typedef u64      b64;
#define b8_TRUE  (1)
#define b8_FALSE (0)

typedef struct {
    i32 x;
    i32 y;
} vec2_i32;

typedef struct {
    f32 x;
    f32 y;
} vec2_f32; 

internal b8 vec2_i32_is_equal(vec2_i32 a, vec2_i32 b)
{
    return a.x == b.x && a.y == b.y;
}

// Macros
#define MEMZERO(s) memset(&(s), 0, sizeof(s))

#endif /* BASE_DEP_H_ */