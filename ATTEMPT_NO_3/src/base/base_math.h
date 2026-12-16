#ifndef BASE_MATH_H_
#define BASE_MATH_H_

#include "base_raw.h"
#include "base_types.h"
#include "base_io.h"

#include <math.h>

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
        int32_t v[3];
        struct
        {
            int32_t x;
            int32_t y;
            int32_t z;
        };
    };
} vec3_i32;

typedef struct {
    union
    {
        int32_t v[4];
        struct
        {
            int32_t x;
            int32_t y;
            int32_t z;
            int32_t w;
        };
    };
} vec4_i32;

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
#define BASED_PI (3.14159265358979323846)

BASE_MATH_API float32 bm_lerp(float32 t, float32 start, float32 end)
{
    return start + t * (end-start);
}
 
// https://stackoverflow.com/questions/5731863/mapping-a-numeric-range-onto-another
// fucking goats, stack overflow type place shoudl be preserved at all cost.
BASE_MATH_API uint32_t bm_linear_map(uint32_t input_value,
    uint32_t input_start, uint32_t input_end, uint32_t output_start, uint32_t output_end)
{
    float32 slope = 1.0f * (output_end-output_start) / (input_end-input_start);
    return (uint32_t)(output_start + slope * (input_value - input_start));
}

BASE_MATH_API float32 deg_to_rad(float32 degrees)
{
    return degrees * (BASED_PI/180.0f);
}

BASE_MATH_API float32 rad_to_deg(float32 radians)
{
    return radians * (180.0f/BASED_PI);    
}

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

/////////////
// vec3_i32
BASE_MATH_API vec3_i32 vec3_i32_add(vec3_i32 a, vec3_i32 b)
{
    return vec3_i32{a.x + b.x, a.y + b.y, a.z + b.z};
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

BASE_MATH_API float32 vec3_f32_dot(vec3_f32 a, vec3_f32 b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

BASE_MATH_API vec3_f32 vec3_f32_cross(vec3_f32 a, vec3_f32 b)
{
    return vec3_f32{a.y * b.z - a.z * b.y,
                    a.z * b.x - a.x * b.z,
                    a.x * b.y - a.y * b.x};
}

// TODO(eter): read on Fast Inverse Square Root (Quake III trick)  
BASE_MATH_API vec3_f32 vec3_f32_norm(vec3_f32 v)
{
    float32 len = vec3_f32_len(v);
    if (!float32_is_nearly_zero(len))
    {
        float32 reciprocal_len = 1.0f / len;
        return vec3_f32{v.x*reciprocal_len, v.y*reciprocal_len, v.z*reciprocal_len};
    }
    return vec3_f32{0.0f, 0.0f, 0.0f};
}

///////////////
// mat4x4_f32 
BASE_MATH_API void mat4x4_f32_identity(mat4x4_f32* m)
{
    PERMA_ASSERT(m);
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

BASE_MATH_API void mat4x4_f32_set_translate(mat4x4_f32* m, vec3_f32 translate)
{
    PERMA_ASSERT(m);
    m->mm[3][0] = translate.x;
    m->mm[3][1] = translate.y;
    m->mm[3][2] = translate.z;
}

BASE_MATH_API void mat4x4_f32_set_scale(mat4x4_f32* m, vec3_f32 scale)
{
    PERMA_ASSERT(m);
    m->mm[0][0] = scale.x;
    m->mm[1][1] = scale.y;
    m->mm[2][2] = scale.z;
}

BASE_MATH_API void mat4x4_f32_create_translate(mat4x4_f32* m, vec3_f32 translate)
{
    PERMA_ASSERT(m);
    mat4x4_f32_identity(m);
    m->mm[3][0] = translate.x;
    m->mm[3][1] = translate.y;
    m->mm[3][2] = translate.z;
}

BASE_MATH_API void mat4x4_f32_create_scale(mat4x4_f32* m, vec3_f32 scale)
{
    PERMA_ASSERT(m);
    mat4x4_f32_identity(m);
    m->mm[0][0] = scale.x;
    m->mm[1][1] = scale.y;
    m->mm[2][2] = scale.z;
}

BASE_MATH_API void mat4x4_f32_create_rot_x(mat4x4_f32* m, float32 radians)
{
    PERMA_ASSERT(m);
    mat4x4_f32_identity(m);
    float32 c = cosf(radians);
    float32 s = sinf(radians);

    m->mm[1][1] = c;
    m->mm[1][2] = -s;
    m->mm[2][1] = s;
    m->mm[2][2] = c;
}

BASE_MATH_API void mat4x4_f32_create_rot_y(mat4x4_f32* m, float32 radians)
{
    PERMA_ASSERT(m);
    mat4x4_f32_identity(m);
    float32 c = cosf(radians);
    float32 s = sinf(radians);

    m->mm[0][0] = c;
    m->mm[0][2] = -s;
    m->mm[2][0] = s;
    m->mm[2][2] = c;
}

BASE_MATH_API void mat4x4_f32_create_rot_z(mat4x4_f32* m, float32 radians)
{
    PERMA_ASSERT(m);
    mat4x4_f32_identity(m);
    float32 c = cosf(radians);
    float32 s = sinf(radians);

    m->mm[0][0] = c;
    m->mm[0][1] = s;
    m->mm[1][0] = -s;
    m->mm[1][1] = c;
}

BASE_MATH_API void mat4x4_f32_mul(mat4x4_f32* a, mat4x4_f32* b, mat4x4_f32* result)
{
    // [A]*[B] = [result] thats how it looks on paper (right and down).
    PERMA_ASSERT(result);
    PERMA_ASSERT(a);
    PERMA_ASSERT(b);
    mat4x4_f32_identity(result);

    result->mm[0][0] = a->mm[0][0]*b->mm[0][0] + a->mm[1][0]*b->mm[0][1] + a->mm[2][0]*b->mm[0][2] + a->mm[3][0]*b->mm[0][3];
    result->mm[1][0] = a->mm[0][0]*b->mm[1][0] + a->mm[1][0]*b->mm[1][1] + a->mm[2][0]*b->mm[1][2] + a->mm[3][0]*b->mm[1][3];
    result->mm[2][0] = a->mm[0][0]*b->mm[2][0] + a->mm[1][0]*b->mm[2][1] + a->mm[2][0]*b->mm[2][2] + a->mm[3][0]*b->mm[2][3];
    result->mm[3][0] = a->mm[0][0]*b->mm[3][0] + a->mm[1][0]*b->mm[3][1] + a->mm[2][0]*b->mm[3][2] + a->mm[3][0]*b->mm[3][3];

    result->mm[0][1] = a->mm[0][1]*b->mm[0][0] + a->mm[1][1]*b->mm[0][1] + a->mm[2][1]*b->mm[0][2] + a->mm[3][1]*b->mm[0][3]; 
    result->mm[1][1] = a->mm[0][1]*b->mm[1][0] + a->mm[1][1]*b->mm[1][1] + a->mm[2][1]*b->mm[1][2] + a->mm[3][1]*b->mm[1][3]; 
    result->mm[2][1] = a->mm[0][1]*b->mm[2][0] + a->mm[1][1]*b->mm[2][1] + a->mm[2][1]*b->mm[2][2] + a->mm[3][1]*b->mm[2][3]; 
    result->mm[3][1] = a->mm[0][1]*b->mm[3][0] + a->mm[1][1]*b->mm[3][1] + a->mm[2][1]*b->mm[3][2] + a->mm[3][1]*b->mm[3][3]; 

    result->mm[0][2] = a->mm[0][2]*b->mm[0][0] + a->mm[1][2]*b->mm[0][1] + a->mm[2][2]*b->mm[0][2] + a->mm[3][2]*b->mm[0][3];
    result->mm[1][2] = a->mm[0][2]*b->mm[1][0] + a->mm[1][2]*b->mm[1][1] + a->mm[2][2]*b->mm[1][2] + a->mm[3][2]*b->mm[1][3];
    result->mm[2][2] = a->mm[0][2]*b->mm[2][0] + a->mm[1][2]*b->mm[2][1] + a->mm[2][2]*b->mm[2][2] + a->mm[3][2]*b->mm[2][3];
    result->mm[3][2] = a->mm[0][2]*b->mm[3][0] + a->mm[1][2]*b->mm[3][1] + a->mm[2][2]*b->mm[3][2] + a->mm[3][2]*b->mm[3][3];

    result->mm[0][3] = a->mm[0][3]*b->mm[0][0] + a->mm[1][3]*b->mm[0][1] + a->mm[2][3]*b->mm[0][2] + a->mm[3][3]*b->mm[0][3];
    result->mm[1][3] = a->mm[0][3]*b->mm[1][0] + a->mm[1][3]*b->mm[1][1] + a->mm[2][3]*b->mm[1][2] + a->mm[3][3]*b->mm[1][3];
    result->mm[2][3] = a->mm[0][3]*b->mm[2][0] + a->mm[1][3]*b->mm[2][1] + a->mm[2][3]*b->mm[2][2] + a->mm[3][3]*b->mm[2][3];
    result->mm[3][3] = a->mm[0][3]*b->mm[3][0] + a->mm[1][3]*b->mm[3][1] + a->mm[2][3]*b->mm[3][2] + a->mm[3][3]*b->mm[3][3];
}

BASE_MATH_API void mat4x4_f32_create_perspective_projection(mat4x4_f32* m, float32 fov, float32 aspect, float32 near_plane, float32 far_plane)
{ // TODO: UNDERSTAND THIS! stilllll
    assert(m);
    float32 f = 1.0f / tanf(fov * 0.5f * BASED_PI / 180.0f);

    mat4x4_f32 proj = {0};

    proj.mm[0][0] = f / aspect;
    proj.mm[1][1] = f;
    proj.mm[2][2] = -(far_plane + near_plane) / (far_plane - near_plane);
    proj.mm[2][3] = -1.0f;
    proj.mm[3][2] = -(2.0f * far_plane * near_plane) / (far_plane - near_plane); 

    *m = proj;
}

// thanks scratchapixel.
BASE_MATH_API void mat4x4_f32_create_orthographic_projection(mat4x4_f32* m,
                                                        float32 b, // bottom
                                                        float32 t, // top
                                                        float32 l, // left
                                                        float32 r, // right
                                                        float32 near_plane, float32 far_plane)
{
    assert(m);
    
    mat4x4_f32 proj = {0};

    proj.mm[0][0] = 2 / (r - l);
    proj.mm[0][1] = 0;
    proj.mm[0][2] = 0;
    proj.mm[0][3] = 0;

    proj.mm[1][0] = 0;
    proj.mm[1][1] = 2 / (t - b);
    proj.mm[1][2] = 0;
    proj.mm[1][3] = 0;

    proj.mm[2][0] = 0;
    proj.mm[2][1] = 0;
    proj.mm[2][2] = -2 / (far_plane - near_plane);
    proj.mm[2][3] = 0;

    proj.mm[3][0] = -(r + l) / (r - l);
    proj.mm[3][1] = -(t + b) / (t - b);
    proj.mm[3][2] = -(far_plane + near_plane) / (far_plane - near_plane);
    proj.mm[3][3] = 1;

    *m = proj;
}

BASE_MATH_API void mat4x4_f32_create_lookat_matrix(mat4x4_f32* m, vec3_f32 eye, vec3_f32 center, vec3_f32 up)
{
    assert(m);
    vec3_f32 f = vec3_f32_norm(vec3_f32_sub(center, eye));
    vec3_f32 s = vec3_f32_norm(vec3_f32_cross(f, up));
    vec3_f32 t = vec3_f32_cross(s, f);

    mat4x4_f32 lookat = {0};

    lookat.mm[0][0] = s.x;
    lookat.mm[0][1] = t.x;
    lookat.mm[0][2] = -f.x;
    lookat.mm[0][3] = 0.0f;

    lookat.mm[1][0] = s.y;
    lookat.mm[1][1] = t.y;
    lookat.mm[1][2] = -f.y;
    lookat.mm[1][3] = 0.0f;

    lookat.mm[2][0] = s.z;
    lookat.mm[2][1] = t.z;
    lookat.mm[2][2] = -f.z;
    lookat.mm[2][3] = 0.0f;

    lookat.mm[3][0] = -vec3_f32_dot(s, eye); 
    lookat.mm[3][1] = -vec3_f32_dot(t, eye); 
    lookat.mm[3][2] =  vec3_f32_dot(f, eye); 
    lookat.mm[3][3] = 1.0f; 

    *m = lookat;
}

BASE_MATH_API void mat4x4_f32_debug_print(mat4x4_f32* m)
{
    PERMA_ASSERT(m);
    fprintf(stderr, "[%.2f, %.2f, %.2f, %.2f]\n", m->mm[0][0], m->mm[1][0], m->mm[2][0], m->mm[3][0]);
    fprintf(stderr, "[%.2f, %.2f, %.2f, %.2f]\n", m->mm[0][1], m->mm[1][1], m->mm[2][1], m->mm[3][1]);
    fprintf(stderr, "[%.2f, %.2f, %.2f, %.2f]\n", m->mm[0][2], m->mm[1][2], m->mm[2][2], m->mm[3][2]);
    fprintf(stderr, "[%.2f, %.2f, %.2f, %.2f]\n", m->mm[0][3], m->mm[1][3], m->mm[2][3], m->mm[3][3]);
}

BASE_MATH_API void vec3_f32_debug_print(vec3_f32 v)
{
    fprintf(stderr, "[%.2f, %.2f, %.2f]\n", v.x, v.y, v.z);
}

BASE_MATH_API void vec3_i32_debug_print(vec3_i32 v)
{
    fprintf(stderr, "[%d, %d, %d]\n", v.x, v.y, v.z);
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



// If you are on an architecture using IEEE-754 floating point arithmetic (as in most architectures), then the type float corresponds to single precision, and the type double corresponds to double precision, as described in the standard.

// Let's make some numbers:
// Single precision:

// 32 bits to represent the number, out of which 24 bits are for mantissa. This means that the least significant bit (LSB) has a relative value of 2^(-24) respect to the MSB, which is the "hidden 1", and it is not represented. Therefore, for a fixed exponent, the minimum representable value is 10^(-7.22) times the exponent. What this means is that for a representation in base exponent notation (3.141592653589 E 25), only "7.22" decimal numbers are significant, which in practice means that at least 7 decimals will be always correct.
// Double precision:

// 64 bits to represent the number, out of which 53 bits are for mantissa. Following the same reasoning, expressing 2^(-53) as a power of 10 results in 10^(-15.95), which in term means that at least 15 decimals will be always correct.
