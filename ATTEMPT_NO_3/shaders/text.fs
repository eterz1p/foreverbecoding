#version 460 core
out vec4 frag_color;

uniform sampler2D glyph_atlas;

void main()
{
    frag_color = vec4(1.0, 0.5, 0.5, 1.0);
}