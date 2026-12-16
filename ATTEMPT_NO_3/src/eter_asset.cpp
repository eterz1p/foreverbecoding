#include "base/base_types.h"

#define STB_IMAGE_IMPLEMENTATION
#include "STB/stb_image.h"

#include <assert.h>

// NOTE(eter): Make memory management better for assets.

struct LoadedImage
{
    int32_t width;
    int32_t height;
    int32_t channels;
    uint32_t* pixels;
};

bool_u32 load_first_use = 1;

LoadedImage engine_load_image_from_memory(uint8_t* bytes, uint32_t size)
{
    assert(bytes);

    if (load_first_use)
    { // hackyyy
        stbi_set_flip_vertically_on_load(0);
        load_first_use = 0;
    }

    LoadedImage image = {0};

    int32_t w = 0;
    int32_t h = 0;
    int32_t ch = 0;
    int32_t desired_channels = 4;
    stbi_uc* data = stbi_load_from_memory(bytes, size, &w, &h, &ch, desired_channels);
    if (data == NULL)
    {
        return image;
    }

    image.width = w;
    image.height = h;
    image.channels = desired_channels;
    image.pixels = (uint32_t*)data;

    return image;
}

LoadedImage engine_load_image_from_path(const char* file_name)
{
    assert(file_name);

    if (load_first_use)
    { // hackyyy
        stbi_set_flip_vertically_on_load(0);
        load_first_use = 0;
    }

    LoadedImage image = {0};

    int32_t w = 0;
    int32_t h = 0;
    int32_t ch = 0;
    int32_t desired_channels = 4;
    stbi_uc* data = stbi_load(file_name, &w, &h, &ch, desired_channels);
    if (data == NULL)
    {
        return image;
    }

    image.width = w;
    image.height = h;
    image.channels = desired_channels;
    image.pixels = (uint32_t*)data;

    return image;
}

void engine_free_image(LoadedImage* image)
{
    if (image != NULL && image->pixels != NULL)
    {
        stbi_image_free((stbi_uc*)image->pixels);
        *image = LoadedImage{0};
    }
}