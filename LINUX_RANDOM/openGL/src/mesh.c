#include "mesh.h"

#include <glad/glad.h>

int 
mesh_create( mesh*          mesh,
             const vertex_attrib* attrib,
             size_t         attrib_count,
             const float*         vertices,
             size_t         vertex_count,
             size_t         vertex_size,
             const unsigned int*  indices,
             size_t         indices_count )
{
  mesh->VAO = 0;
  mesh->VBO = 0;
  mesh->EBO = 0;

  glGenVertexArrays(1, &mesh->VAO);
  glGenBuffers(1, &mesh->VBO);

  if (indices != NULL)
    glGenBuffers(1, &mesh->EBO);

  // we bind so we work on this mesh's VAO
  glBindVertexArray(mesh->VAO);

  glBindBuffer(GL_ARRAY_BUFFER, mesh->VBO);

  glBufferData(GL_ARRAY_BUFFER,
               sizeof(float) * vertex_count * vertex_size,
               vertices,
               GL_STATIC_DRAW);

  if (indices != NULL) {

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->EBO);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 sizeof(unsigned int) * indices_count,
                 indices,
                 GL_STATIC_DRAW);

  }

  for (size_t i = 0; i < attrib_count; i++) {

    glVertexAttribPointer(attrib[i].location,
                          attrib[i].components,
                          GL_FLOAT,
                          GL_FALSE,
                          sizeof(float) * vertex_size, // stride
                          (void*)(attrib[i].offset * sizeof(float)));

    glEnableVertexAttribArray(attrib[i].location);

  }

  glBindVertexArray(0); //unbind VAO
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); // Unbind EBO (after VAO !!!)
  return 0;
}

void 
mesh_destroy(mesh* mesh)
{
  if (mesh != NULL) {

    if (mesh->VAO != 0) {
      glDeleteVertexArrays(1, &mesh->VAO);
      mesh->VAO = 0;
    }
    if (mesh->VBO != 0) {
      glDeleteBuffers(1, &mesh->VBO);
      mesh->VBO = 0;
    }
    if (mesh->EBO != 0) {
      glDeleteBuffers(1, &mesh->EBO);
      mesh->EBO = 0;
    }  

  }
}

int 
mesh_bind(mesh* mesh)
{
  if ( mesh == NULL || mesh->VAO == 0 ) {
    return 1;
  }
  glBindVertexArray(mesh->VAO);
  return 0;
}