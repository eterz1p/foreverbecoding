#ifndef MY_CUBE_H
#define MY_CUBE_H

#include "mesh_types.h" // vertex_attrib

static const float cube[] = {
  -0.5f,  0.5f,  0.5f,   1.0f, 0.0f, 0.0f,
  -0.5f, -0.5f,  0.5f,   0.0f, 1.0f, 0.0f,  
   0.5f, -0.5f,  0.5f,   0.0f, 0.0f, 1.0f,
   0.5f,  0.5f,  0.5f,   0.0f, 1.0f, 0.0f,
  -0.5f,  0.5f, -0.5f,   1.0f, 0.0f, 0.0f,
  -0.5f, -0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
   0.5f, -0.5f, -0.5f,   0.0f, 0.0f, 1.0f,
   0.5f,  0.5f, -0.5f,   0.0f, 1.0f, 0.0f,
};

static const vertex_attrib cube_attributes[] = {
  {0, 3, 0},
  {1, 3, 3},
};

static const unsigned int cube_indices[] = {
  // top face
  0, 1, 2,
  0, 2, 3,
  // bottom face
  4, 5, 6,
  4, 6, 7,
  // front face
  2, 1, 5,
  2, 5, 6,
  // back face
  0, 4, 7,
  0, 7, 3,
  // right face
  2, 6, 7,
  2, 7, 3,
  // left face
  1, 5, 4,
  1, 4, 0,
};

// static const unsigned int cube_indices[] = {
//     // Front face (Z = +0.5) - vertices 0,1,2,3
//     0, 1, 2,    // Triangle 1: bottom-left, top-left, top-right  
//     0, 2, 3,    // Triangle 2: bottom-left, top-right, bottom-right

//     // Back face (Z = -0.5) - vertices 4,5,6,7  
//     4, 6, 5,    // Triangle 1: (reversed winding for outward normal)
//     4, 7, 6,    // Triangle 2: (reversed winding for outward normal)

//     // Left face (X = -0.5) - vertices 0,1,4,5
//     4, 5, 1,    // Triangle 1
//     4, 1, 0,    // Triangle 2

//     // Right face (X = +0.5) - vertices 2,3,6,7  
//     2, 6, 7,    // Triangle 1
//     2, 7, 3,    // Triangle 2

//     // Bottom face (Y = -0.5) - vertices 1,2,5,6
//     1, 5, 6,    // Triangle 1  
//     1, 6, 2,    // Triangle 2

//     // Top face (Y = +0.5) - vertices 0,3,4,7
//     0, 4, 7,    // Triangle 1
//     0, 7, 3,    // Triangle 2
// };

#endif