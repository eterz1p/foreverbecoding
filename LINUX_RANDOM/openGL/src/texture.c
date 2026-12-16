#include "texture.h"

#include "glad/glad.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// TODO(mdether7): Add GL error checking, create a macro for
//                 learning purposes.

int
texture_create(texture* tex, const char* filepath)
{
  tex->id          = 0;
  tex->width       = 0;
  tex->height      = 0;
  tex->nr_channels = 0;

  unsigned char* texture_data = stbi_load( filepath,
                                           &tex->width,
                                           &tex->height,
                                           &tex->nr_channels,
                                           0 );
                                          
  if (texture_data == NULL)
    return 1;

  glGenTextures(1, &tex->id);
  if (tex->id == 0) {
    stbi_image_free(texture_data);
    return 1;
  }
    

  glBindTexture(GL_TEXTURE_2D, tex->id);

  // GL_TEXTURE_WRAP_S => controls wrapping mode in the S direction
  //                      (the X axis of texture coordinates).
  // GL_TEXTURE_WRAP_T => same idea in T direction wich is Y axis of text coords.
  //
  // With both S and T set to GL_REPEAT,
  // the texture tiles seamlessly in both directions.
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  // set filtering for minimizing MIN and magnifying MAG 
  // Mag does not need MIPMAP cus mipmaps only ever go down in size not up

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  // NOTE: for the record...
  // glTexParameter i → one integer.
  // glTexParameter f → one float.
  // glTexParameter iv → pointer to integers.
  // glTexParameter fv → pointer to floats.

  GLenum format;
  switch(tex->nr_channels) 
  {
    case 1: format = GL_RED; break;
    case 3: format = GL_RGB; break;
    case 4: format = GL_RGBA; break;
    default:
        stbi_image_free(texture_data);
        return 1; // Unsupported format
  }
  
  glTexImage2D(GL_TEXTURE_2D, // generates texture on the
               0,             // currently bound texture object
               format,
               tex->width,
               tex->height,
               0,
               format,
               GL_UNSIGNED_BYTE,
               texture_data);

  glGenerateMipmap(GL_TEXTURE_2D); // automatically generates all the mipmaps.

  stbi_image_free(texture_data);

  return 0;
} 

int
texture_bind(texture* tex, unsigned int slot)
{
  if (tex == NULL || tex->id == 0)
    return 1;

  glActiveTexture(GL_TEXTURE0 + slot);
  glBindTexture(GL_TEXTURE_2D, tex->id);
  return 0;
}

void
texture_destroy(texture* tex)
{
  if (tex != NULL) {

    if (tex->id != 0) {
      glDeleteTextures(1, &tex->id);
      tex->id = 0;
    }
    tex->width       = 0;
    tex->height      = 0;
    tex->nr_channels = 0;

  }
}