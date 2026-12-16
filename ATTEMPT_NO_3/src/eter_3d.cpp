// eter_3d.cpp
#include "base/base_types.h"
#include "base/base_math.h"

#include <assert.h>

// y=yaw, x=pitch, z=roll, radians
struct rotation
{
    float32 yaw;
    float32 pitch;
    float32 roll;
};

struct transform
{
    vec3_f32 position;
    rotation rotation;
    vec3_f32 scale;
};  

struct aabb
{
    vec3_f32 p_min;
    vec3_f32 p_max;
};

struct plane
{
    vec3_f32 normal;
    float32 d;
};

aabb aabb_create(vec3_f32 p_min, vec3_f32 p_max)
{
    return aabb{p_min, p_max};
}

bool_u32 aabb_is_point_inside(aabb aabbox, vec3_f32 point)
{
    return (point.x >= aabbox.p_min.x && point.x <= aabbox.p_max.x &&
            point.y >= aabbox.p_min.y && point.y <= aabbox.p_max.y &&
            point.z >= aabbox.p_min.z && point.z <= aabbox.p_max.z);
}

//                    Perspective          Orthographic
// View matrix         same                 same
// Projection matrix   divides by z         ignores z depth
// Depth still exists  yes (rendering)      yes (sorting)
// spherical coords/Mouse look    makes sense  rarely used

vec3_f32 direction_vector_from_spherical_coordinates(float32 yaw, float32 pitch)
{
    // NOTE(eter): Assumes r/p/pole that extends from 0,0,0 is 1
    vec3_f32 dir = {0};

    yaw = deg_to_rad(yaw);
    pitch = deg_to_rad(pitch);

    dir.x = cosf(yaw) * cosf(pitch);
    dir.y = sinf(pitch);
    dir.z = sinf(yaw) * cosf(pitch);

    return vec3_f32_norm(dir);
}

void create_view_matrix(mat4x4_f32* view, float32 yaw, float32 pitch, vec3_f32 pos)
{
    assert(view);
    vec3_f32 dir = direction_vector_from_spherical_coordinates(yaw, pitch); 
    dir = vec3_f32_add(pos, dir);
    vec3_f32 up = {0.0f, 1.0f, 0.0f};
    mat4x4_f32_create_lookat_matrix(view, pos, dir, up);
}

// BASE_MATH_API void mat4x4_f32_create_scale(mat4x4_f32* m, vec3_f32 scale)
// {
//     PERMA_ASSERT(m);
//     mat4x4_f32_identity(m);
//     m->mm[0][0] = scale.x;
//     m->mm[1][1] = scale.y;
//     m->mm[2][2] = scale.z;
// }

void create_2d_view_matrix(mat4x4_f32* view, vec2_f32 pos, float32 zoom)
{
    assert(view);

    mat4x4_f32 trans;
    vec3_f32 translate_vec; 
    translate_vec.x = -pos.x; 
    translate_vec.y = -pos.y; 
    translate_vec.z = 0.0f;
    mat4x4_f32_create_translate(&trans, translate_vec);

    mat4x4_f32 scale;
    vec3_f32 scale_vec; 
    scale_vec.x = zoom; 
    scale_vec.y = zoom; 
    scale_vec.z = 1.0f; 
    mat4x4_f32_create_scale(&scale, scale_vec);

    mat4x4_f32_mul(&scale, &trans, view); 
}

transform transform_get_default(void)
{
    transform t = {0};
    t.position = vec3_f32{0.0f, 0.0f, 0.0f};
    t.rotation.pitch = 0.0f;
    t.rotation.yaw = 0.0f;
    t.rotation.roll = 0.0f;
    t.scale = vec3_f32{1.0f, 1.0f, 1.0f};
    return t;
}

transform transform_create(vec3_f32 pos, rotation rot, vec3_f32 scale)
{
    transform t = {0};
    t.position = pos;
    t.rotation = rot;
    t.scale = scale;
    return t;
}

void transform_to_model_matrix(mat4x4_f32* model, transform* transform)
{
    assert(model);
    assert(transform);

    mat4x4_f32 scale;
    mat4x4_f32_create_scale(&scale, transform->scale);

    mat4x4_f32 rot_x;
    mat4x4_f32 rot_y;
    mat4x4_f32 rot_z;
    mat4x4_f32_create_rot_x(&rot_x, transform->rotation.pitch);
    mat4x4_f32_create_rot_y(&rot_y, transform->rotation.yaw);
    mat4x4_f32_create_rot_z(&rot_z, transform->rotation.roll);
    mat4x4_f32 temp;
    mat4x4_f32 rot_combined;
    mat4x4_f32_mul(&rot_y, &rot_x, &temp); 
    mat4x4_f32_mul(&temp, &rot_z, &rot_combined); 

    mat4x4_f32 translate;
    mat4x4_f32_create_translate(&translate, transform->position);

    mat4x4_f32 temp2;
    mat4x4_f32_mul(&rot_combined, &scale, &temp2);
    mat4x4_f32_mul(&translate, &temp2, model);
}

// #version 330 core

// // Position of the vertex
// layout (location = 0) in vec3 in_position; 

// // The Face ID integer we passed from C (0 to 5)
// layout (location = 1) in int in_face_id;   

// // Our constant lookup table
// const vec3 NORMALS[6] = vec3[](
//     vec3(-1.0,  0.0,  0.0), // 0: Left
//     vec3( 1.0,  0.0,  0.0), // 1: Right
//     vec3( 0.0, -1.0,  0.0), // 2: Bottom
//     vec3( 0.0,  1.0,  0.0), // 3: Top
//     vec3( 0.0,  0.0, -1.0), // 4: Back
//     vec3( 0.0,  0.0,  1.0)  // 5: Front
// );

// out vec3 v_normal; // To pass to the fragment shader for lighting

// void main() {
//     gl_Position = vec4(in_position, 1.0);

//     // Look up the normal vector using the ID we passed in!
//     vec3 vertex_normal = NORMALS[in_face_id];
    
//     v_normal = vertex_normal;
// }