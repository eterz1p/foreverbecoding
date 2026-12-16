#ifndef MY_TEXTURE_H
#define MY_TEXTURE_H

typedef struct texture_s {

  unsigned int id;  // openGL type object

  int width;       

  int height;

  int nr_channels;   // 1 => grayscale image
                     // 2 => grayscale + alpha 
                     // 3 => RGB
                     // 4 => RGBA

} texture;

int
texture_create(texture* tex, const char* filepath);

void
texture_destroy(texture* tex);

int
texture_bind(texture* tex, unsigned int slot);

#endif