#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include "../elog.h"

struct RenderRect
{
    SDL_FRect rect;
    SDL_FColor color;
};

struct RenderText
{
    SDL_FPoint pos;
    SDL_FColor color;
    TTF_Text* text;
};

enum
{
    RENDER_KIND_RECT = 0,
    RENDER_KIND_TEXT,
};

struct RenderCommand
{
    uint32_t tag;
    union
    {
        RenderRect rect_kind;
        RenderText text_kind;
    };
};

#define MAX_RENDER_COMMANDS (1024)
RenderCommand render_commands[MAX_RENDER_COMMANDS];
uint32_t render_command_count;

internal void register_render_command(RenderCommand command)
{
    if (render_command_count < MAX_RENDER_COMMANDS-1) 
    {
        render_commands[render_command_count++] = command;
        //elog("[RENDERER INFO]: Added something to render command buffer!");
    }
    else
    {
        elog("[RENDERER INFO]: Render command buffer full!");
    }
}

inline void render_rect(SDL_FRect rect, SDL_FColor color)
{
    RenderCommand command;
    command.tag = RENDER_KIND_RECT;
    command.rect_kind.rect = rect;
    command.rect_kind.color = color;
    register_render_command(command);
}

inline void render_text(TTF_Text* text, f32 x, f32 y, SDL_FColor color)
{
    RenderCommand command;
    command.tag = RENDER_KIND_TEXT;
    command.text_kind.color = color;
    command.text_kind.pos = SDL_FPoint{x, y};
    command.text_kind.text = text;
    register_render_command(command);
}

void render_flush(void)
{
    SDL_SetRenderTarget(g_renderer, NULL);
    SDL_SetRenderDrawColorFloat(g_renderer, 0.0f, 0.0f, 0.0f, 1.0f);
    SDL_RenderClear(g_renderer);

    for (int i = 0; i < render_command_count; i++)
    {
        RenderCommand command = render_commands[i];

        switch (command.tag)
        {
            case RENDER_KIND_RECT:
            {
                SDL_SetRenderDrawColorFloat(g_renderer,
                            command.rect_kind.color.r,
                            command.rect_kind.color.g,
                            command.rect_kind.color.b,
                            command.rect_kind.color.a);
                SDL_RenderFillRect(g_renderer, &command.rect_kind.rect);
            } break;
            case RENDER_KIND_TEXT:
            {   
                TTF_SetTextColorFloat(command.text_kind.text,
                            command.text_kind.color.r,
                            command.text_kind.color.g,
                            command.text_kind.color.b,
                            command.text_kind.color.a);
                TTF_DrawRendererText(command.text_kind.text, command.text_kind.pos.x, command.text_kind.pos.y);
            } break;
            default: {
                elog("[RENDERER WARNING]: Unknown kind!");
            } break;
        }
    }

    render_command_count = 0;
    SDL_RenderPresent(g_renderer);
}