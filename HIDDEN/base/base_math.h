#ifndef BASE_MATH_H_
#define BASE_MATH_H_

#include "base_raw.h"
#include "base_types.h"

#include <math.h>
#include <assert.h>

typedef struct {
    union
    {
        int32_t v[2];
        struct
        {
            int32_t x;
            int32_t y;
        };
    };
} vec2_i32;

typedef struct {
    union
    {
        float32 v[2];
        struct
        {
            float32 x;
            float32 y;
        };
    };
} vec2_f32; 

typedef struct {
    union
    {
        float32 v[3];
        struct
        {
            float32 x;
            float32 y;
            float32 z;
        };
    };
} vec3_f32;

typedef struct {
    union
    {
        float32 m[16];
        float32 mm[4][4];
    };
} mat4x4_f32;

#define BASE_MATH_API static inline
#define BASE_MATH_FLOAT32_EPSILON (1e-6f)

BASE_MATH_API bool_u32 float32_is_nearly_zero(float32 f)
{
    return (ABS_F32(f) < BASE_MATH_FLOAT32_EPSILON);
}

//////////// 
// vec2_i32 
BASE_MATH_API bool_u32 vec2_i32_is_equal(vec2_i32 a, vec2_i32 b)
{
    return a.x == b.x && a.y == b.y;
}

BASE_MATH_API vec2_i32 vec2_i32_add(vec2_i32 a, vec2_i32 b)
{
    return vec2_i32{a.x + b.x, a.y + b.y};
}

BASE_MATH_API vec2_i32 vec2_i32_sub(vec2_i32 a, vec2_i32 b)
{
    return vec2_i32{a.x - b.x, a.y - b.y};
}

////////////
// vec3_f32
BASE_MATH_API vec3_f32 vec3_f32_add(vec3_f32 a, vec3_f32 b)
{
    return vec3_f32{a.x + b.x, a.y + b.y, a.z + b.z};
}

BASE_MATH_API vec3_f32 vec3_f32_sub(vec3_f32 a, vec3_f32 b)
{
    return vec3_f32{a.x - b.x, a.y - b.y, a.z - b.z};
}

BASE_MATH_API vec3_f32 vec3_f32_scale(vec3_f32 v, float32 scale)
{
    return vec3_f32{v.x*scale, v.y*scale, v.z*scale};
}

BASE_MATH_API float32 vec3_f32_len(vec3_f32 v)
{
    return sqrtf(SQUARE(v.x) + SQUARE(v.y) + SQUARE(v.z));
}

BASE_MATH_API float32 vec3_f32_len_squared(vec3_f32 v)
{
    return (SQUARE(v.x) + SQUARE(v.y) + SQUARE(v.z));
}

// TODO(eter): read on Fast Inverse Square Root (Quake III trick)  
BASE_MATH_API vec3_f32 vec3_f32_norm(vec3_f32 v)
{
    float32 len = vec3_f32_len(v);
    if (!float32_is_nearly_zero(len))
    {
        float32 inv_len = 1.0f / len;
        return vec3_f32{v.x*inv_len, v.y*inv_len, v.z*inv_len};
    }
    return vec3_f32{0.0f, 0.0f, 0.0f};
}

///////////////
// mat4x4_f32 
BASE_MATH_API void mat4x4_f32_identity(mat4x4_f32* m)
{
    assert(m);
    m->mm[0][0] = 1.0f;
    m->mm[0][1] = 0.0f;
    m->mm[0][2] = 0.0f;
    m->mm[0][3] = 0.0f;

    m->mm[1][0] = 0.0f;
    m->mm[1][1] = 1.0f;
    m->mm[1][2] = 0.0f;
    m->mm[1][3] = 0.0f;

    m->mm[2][0] = 0.0f;
    m->mm[2][1] = 0.0f;
    m->mm[2][2] = 1.0f;
    m->mm[2][3] = 0.0f;

    m->mm[3][0] = 0.0f;
    m->mm[3][1] = 0.0f;
    m->mm[3][2] = 0.0f;
    m->mm[3][3] = 1.0f;
}

// Set the OpenGL orthographic projection matrix
// void glOrtho(
//     const float &b, const float &t, const float &l, const float &r,
//     const float &n, const float &f,
//     Matrix44f &M)
// {
//     // Set the OpenGL orthographic projection matrix
//     M[0][0] = 2 / (r - l);
//     M[0][1] = 0;
//     M[0][2] = 0;
//     M[0][3] = 0;

//     M[1][0] = 0;
//     M[1][1] = 2 / (t - b);
//     M[1][2] = 0;
//     M[1][3] = 0;

//     M[2][0] = 0;
//     M[2][1] = 0;
//     M[2][2] = -2 / (f - n);
//     M[2][3] = 0;

//     M[3][0] = -(r + l) / (r - l);
//     M[3][1] = -(t + b) / (t - b);
//     M[3][2] = -(f + n) / (f - n);
//     M[3][3] = 1;
// }

#endif /* BASE_MATH_H_ */