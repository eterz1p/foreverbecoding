#ifndef MY_MESH_TYPES_H
#define MY_MESH_TYPES_H

typedef struct vertex_attrib_s {

  int location;      // attribute location (0, 1, 2...)

  int components;    // how many floats (3 for xyz, 2 for uv etc...)

  int offset;        // offset in floats from start of vertex

} vertex_attrib;

typedef struct mesh_s {

  unsigned int  VBO;

  unsigned int  VAO;

  unsigned int  EBO;

} mesh;

#endif