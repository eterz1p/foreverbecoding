#ifndef MY_MESH_H
#define MY_MESH_H

#include "mesh_types.h"
#include <stddef.h>

int 
mesh_create( mesh*                      mesh,
             const vertex_attrib*       attrib,
             size_t                     attrib_count,
             const float*               vertices,
             size_t                     vertex_count,
             size_t                     vertex_size,
             const unsigned int*        indices,
             size_t                     indices_count );

void 
mesh_destroy(mesh* mesh);

int
mesh_bind(mesh* mesh);

#endif