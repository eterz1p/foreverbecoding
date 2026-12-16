#version 460 core

in vec3 pass_norm;
in vec2 pass_uv;

// FOR INTEGERS USE FLAT
//flat in int pass_block_id;

out vec4 frag_color;

// 1. Add the texture sampler uniform
uniform sampler2D our_texture;

void main()
{
    // 2. Sample the texture using the incoming UV coordinates
    frag_color = texture(our_texture, pass_uv);
}

// int within_triangle = gl_VertexID % 3; // 0, 1, or 2

// // Scalar
// float  f = 1.0;
// int    i = 1;
// bool   b = true;
// uint   u = 1u;

// // Vector
// vec2  v2 = vec2(1.0, 2.0);
// vec3  v3 = vec3(1.0, 2.0, 3.0);
// vec4  v4 = vec4(1.0, 2.0, 3.0, 4.0);

// ivec2 iv = ivec2(1, 2);    // int vector
// uvec2 uv = uvec2(1u, 2u);  // uint vector
// bvec2 bv = bvec2(true, false); // bool vector

// // Matrix
// mat2 m2 = mat2(1.0); // identity
// mat3 m3 = mat3(1.0);
// mat4 m4 = mat4(1.0);

// // Swizzling
// vec4 c = vec4(1.0, 2.0, 3.0, 4.0);
// vec2 a = c.xy;     // (1.0, 2.0)
// vec3 b2 = c.zyx;   // (3.0, 2.0, 1.0)  -- can reorder
// vec3 rgb = c.rgb;  // same as .xyz
// float w = c.w;     // same as .a / .q

// // Construction tricks
// vec3 up  = vec3(0.0);          // all zeros
// vec3 pos = vec3(v2, 1.0);      // expand smaller vec
// vec4 col = vec4(v3, 1.0);      // common for color+alpha