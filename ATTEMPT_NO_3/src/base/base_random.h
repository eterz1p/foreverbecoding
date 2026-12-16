#ifndef BASE_RANDOM_H_
#define BASE_RANDOM_H_

#include "base/base_types.h"

// https://excamera.com/sphinx/article-xorshift.html
static uint32_t random_xorshift(uint32_t* seed)
{
    assert(seed);
    *seed ^= *seed << 13;
    *seed ^= *seed >> 17;
    *seed ^= *seed << 5;
    return *seed;
}

static float32 random_float_0_to_1(uint32_t* seed)
{
    uint32_t r = random_xorshift(seed);
    float32 fnorm = (float32)(r) / UINT32_MAX;
    return fnorm;
}

static int32_t random_int32_t(uint32_t* seed)
{
    uint32_t r = random_xorshift(seed);
    return (int32_t)r;
}

// linear remapping :D
static uint32_t random_range_uint32_t(uint32_t* seed, uint32_t min, uint32_t max)
{
    uint32_t r = random_xorshift(seed);
    float64 slope = ((float64)(max - min + 1) / ((float64)UINT32_MAX + 1.0));
    uint32_t remapped = (uint32_t)(min + slope * r);
    assert(remapped >= min && remapped <= max);
    return remapped;
}

#endif /* BASE_RANDOM_H_ */