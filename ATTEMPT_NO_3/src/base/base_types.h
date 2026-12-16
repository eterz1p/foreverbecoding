#ifndef BASE_TYPES_H_
#define BASE_TYPES_H_

#include <stdint.h>

// Base types
typedef uint8_t  bool_u8;
typedef uint16_t bool_u16;
typedef uint32_t bool_u32;
typedef uint64_t bool_u64;
typedef float    float32;
typedef double   float64;

#define U8_PTR(ptr) ((uint8_t *)(ptr))

#endif /* BASE_TYPES_H_ */