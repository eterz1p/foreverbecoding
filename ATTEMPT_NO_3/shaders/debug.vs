#version 460 core

layout(location=0) in vec3 pos;

uniform mat4 m;
uniform mat4 v;
uniform mat4 p;

// NOTE(eter): remember to use flats to pass data that you dont want to be interpolated.
// Ex. out flat int something;
out vec3 line_color;

void main()
{
    int curr_vert = gl_VertexID;

    if (curr_vert >= 0 && curr_vert < 2)
    { // red
        line_color = vec3(1.0, 0.0, 0.0);
    }
    else if (curr_vert >= 2 && curr_vert < 4)
    { // green
        line_color = vec3(0.0, 1.0, 0.0);
    }
    else if (curr_vert >= 4 && curr_vert < 6)
    { // blue
        line_color = vec3(0.0, 0.0, 1.0);
    }

    // pass id to fragment shader for debug coloring
    gl_Position = p * v * m * vec4(pos, 1.0);
}

// Performance Note: While syntactically correct, extensive use of dynamic if statements
// (branching) inside shaders can sometimes hurt performance on the GPU.
// If you are just using it for a small conditional check, you are completely fine.
// If you find yourself needing to choose between two values based on a condition,
// you can often use the built-in mix() or step() functions for better optimization.

