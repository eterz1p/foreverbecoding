#include <enet/enet.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <stdint.h>
#include <assert.h>
#include "../elog.h"

// NOTE: this is presuably cheaper to doo.
// // score changed - update the text object
// TTF_SetTextString(score_text, "Score: 100", 0);
// // then just keep drawing it each frame as normal

// CHEATSHEET
// SDL_RenderRect outline only (1px border)
// SDL_RenderFillRect solid filled rectangle
// SDL_RenderRects multiple outlines at once
// SDL_RenderFillRects multiple filled at once

#define global static
#define internal static
#define local_persist static

typedef float f32;
typedef double f64;
typedef uint32_t bool_u32;

internal uint32_t id_get_next(void)
{ // single threaded
    local_persist uint32_t next = 0;
    return next++;
}

internal int32_t window_width = 800;
internal int32_t window_height = 600;
internal SDL_Window* g_window;
internal SDL_Renderer* g_renderer;
internal TTF_TextEngine* g_text_engine;
internal TTF_Font* g_iosevka_32;
internal TTF_Font* g_iosevka_64;

internal int sdl_initialize(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, 
            "Could not init sdl: %s\n", SDL_GetError());
        return (1);
    }

    if (!SDL_CreateWindowAndRenderer("Hello Chat", window_width, window_height, 0, &g_window, &g_renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
            "Couldn't create window and renderer: %s\n", SDL_GetError());
        return (1);
    }
    SDL_SetRenderVSync(g_renderer, 1);

    if (!TTF_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
            "Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
        return (1);
    }

    g_text_engine = TTF_CreateRendererTextEngine(g_renderer);
    g_iosevka_32 = TTF_OpenFont("IosevkaCharon-Regular.ttf", 32);
    g_iosevka_64 = TTF_OpenFont("IosevkaCharon-Regular.ttf", 64);
    assert(g_text_engine); // TODO: change this.
    assert(g_iosevka_32);
    assert(g_iosevka_64);

    return (0);
}
internal void sdl_deinitialize(void)
{
    TTF_DestroyRendererTextEngine(g_text_engine);
    TTF_Quit();

    SDL_DestroyRenderer(g_renderer);
    SDL_DestroyWindow(g_window);
    SDL_Quit();
}
internal SDL_Texture* sdl_make_texture_target(int w, int h)
{
    SDL_Texture* target_texture = SDL_CreateTexture(g_renderer,
    SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_TARGET, w, h);
    if (target_texture)
    {
        SDL_SetTextureScaleMode(target_texture, SDL_SCALEMODE_NEAREST);
        return target_texture;
    }
    else
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
           "Could not create texture: %s\n", SDL_GetError());
        return NULL;
    }
}

struct UiElement
{
    SDL_FRect rect;
    uint32_t id;
    bool_u32 hover;
};

struct UiElementButton
{
    UiElement base;
    TTF_Text* rendered_text;
    void (*routine)(void* userdata);
};

struct UiElementTextBox
{
    UiElement base;   
    TTF_Text* rendered_text;
    char input[MAX_INPUT];
    uint32_t caret;
};

#define UI_BUTTON_TEXT_MAX (32)
struct Button 
{
    char text[UI_BUTTON_TEXT_MAX];
    SDL_FRect rect;
    TTF_Text* rendered_text;
    uint32_t id;
    bool hover;
    void (*routine)(void *userdata);// <= TRY ME OUT!
};

internal void button_set_text(Button* button, const char* str)
{
    snprintf(button->text, sizeof(button->text), str);
    button->rendered_text = TTF_CreateText(g_text_engine, g_iosevka_32, button->text, 0);
    assert(button->rendered_text);
}

// main menu
enum
{
    MAIN_MENU_BUTTON_START = 0,    
    MAIN_MENU_BUTTON_QUIT,    
    MAIN_MENU_BUTTON_COUNT,    
};

enum
{
    COLOR_ON_NOT_HOVER = 0,
    COLOR_ON_HOVER,
    COLOR_COUNT, 
};

struct MainMenu
{
    Button buttons[MAIN_MENU_BUTTON_COUNT];
    uint32_t buttons_count = MAIN_MENU_BUTTON_COUNT;
    SDL_FColor text_colors[COLOR_COUNT];
    SDL_FColor color_logo;
    TTF_Text* text_logo;
    f32 logo_pos_x;
    f32 logo_pos_y;
};

enum
{
    LOGIN_BUTTON_CONNECT = 0,    
    LOGIN_BUTTON_BACK,    
    LOGIN_BUTTON_COUNT,    
};

#define MAX_INPUT (32)
struct LoginScreen
{
    Button buttons[LOGIN_BUTTON_COUNT]; 
    uint32_t buttons_count = LOGIN_BUTTON_COUNT;
    SDL_FColor color_on_hover;
    SDL_FColor color_on_not_hover;

    char input_data[MAX_INPUT];
    bool input_hover;
    SDL_FRect input_box_rect;
    uint32_t input_caret;
};

void start_routine(void* data);
void quit_routine(void* data);
void connect_routine(void* data);
void back_routine(void* data);

internal int main_menu_init(MainMenu* menu, LoginScreen* login)
{
    assert(menu);
    if (!menu)
    {
        return (1);
    }

    const char logo[] = "Super Chat App.";
    menu->text_colors[COLOR_ON_NOT_HOVER] = SDL_FColor{0.2f, 1.0f, 0.5f, 1.0f};
    menu->text_colors[COLOR_ON_HOVER] = SDL_FColor{1.0f, 0.0f, 1.0f, 1.0f};
    menu->text_logo = TTF_CreateText(g_text_engine, g_iosevka_64, logo, 0);
    assert(menu->text_logo);
    menu->color_logo = SDL_FColor {1.0f, 0.0f, 1.0f, 1.0f};
    int str_w;
    int str_h; 
    TTF_GetStringSize(g_iosevka_64, logo, 0, &str_w, &str_h);
    f32 cx = (window_width/2)-(str_w/2); 
    f32 cy = (window_height/2)-(str_h/2);
    menu->logo_pos_x = cx;
    menu->logo_pos_y = cy - (2.0f*str_h);

    f32 button_width = 300.0f;
    f32 button_height = 100.0f;
    f32 button_gap = 15.0f;
    f32 relatively_centered_x = (window_width/2)-(button_width/2); 
    f32 relatively_centered_y = (window_height/2)-(button_height/2);

    // Start
    Button* start = &menu->buttons[MAIN_MENU_BUTTON_START];
    start->rect = SDL_FRect{relatively_centered_x, relatively_centered_y, button_width, button_height};
    button_set_text(start, "Start");
    start->id = id_get_next();
    start->hover = false;
    start->routine = start_routine; 

    // Quit
    Button* quit = &menu->buttons[MAIN_MENU_BUTTON_QUIT];
    quit->rect = SDL_FRect{relatively_centered_x, relatively_centered_y + button_height + button_gap, button_width, button_height};
    button_set_text(quit, "Quit");
    quit->id = id_get_next();
    quit->hover = false;
    quit->routine = quit_routine;

    /////////////////
    // LOGIN SCREEN 
    login->color_on_hover = SDL_FColor{0.2f, 1.0f, 0.5f, 1.0f};
    login->color_on_not_hover = SDL_FColor{1.0f, 0.0f, 1.0f, 1.0f};

    Button* connect = &login->buttons[LOGIN_BUTTON_CONNECT];
    connect->rect = SDL_FRect{relatively_centered_x, relatively_centered_y, button_width, button_height};
    button_set_text(connect, "Connect");
    connect->id = id_get_next();
    connect->hover = false;
    connect->routine = connect_routine;

    Button* back = &login->buttons[LOGIN_BUTTON_BACK];
    back->rect = SDL_FRect{relatively_centered_x, relatively_centered_y + button_height + button_gap, button_width, button_height};
    button_set_text(back, "Back");
    back->id = id_get_next();
    back->hover = false;
    back->routine = back_routine;

    ///////////// 
    // InputBox 
    f32 inputbox_width = 420.0f;
    f32 inputbox_height = 120.0f;
    f32 cxx = (window_width/2)-(inputbox_width/2); 
    f32 cyy = (window_height/2)-(inputbox_width/2);
    login->input_box_rect = SDL_FRect{cxx, cyy, inputbox_width, inputbox_height};


    return (0);
}

enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_LOGIN,
    SCREEN_CHAT,
};

struct AppState 
{

};

struct State
{
    char input[MAX_INPUT];
    int caret;
    MainMenu main_menu;
    LoginScreen login_menu;
    bool done;
    bool mouse_left_clicked;
    bool mouse_right_clicked;
    f32 mouseX;
    f32 mouseY;
    int screen;
    int prev_screen;
};

void start_routine(void* data)
{
    State* state = (State*)data;
    const char* str = "Hello";
    elog(str);
    state->prev_screen = state->screen;
    state->screen = SCREEN_LOGIN;
}

void quit_routine(void* data)
{
    State* state = (State*)data;
    state->done = true;
}

void connect_routine(void* data)
{
    State* state = (State*)data;
    const char* str = "Log me in";
    elog(str);
}

void back_routine(void* data)
{
    State* state = (State*)data;
    int prev_cache_screen = state->prev_screen; 
    state->prev_screen = state->screen;
    state->screen = prev_cache_screen;
}

global State g_state;

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    if (sdl_initialize() > 0)
    {
        elog("[FAILED]: SDL failed to initialize!");
        return (1);
    }
    else
    {
        elog("[SUCCESS]: SDL initialization");
    }
    
    if (enet_initialize() > 0) 
    {
        elog("[FAILED]: Enet initialization!");
        elog("[INFO]: Continnuing without multi support");
    }
    else
    {
        elog("[SUCCESS]: Enet initialization");
        atexit(enet_deinitialize);
    }

    main_menu_init(&g_state.main_menu, &g_state.login_menu);

    uint64_t last = SDL_GetTicksNS();
    while (!g_state.done)
    {
        g_state.mouse_right_clicked = false;
        g_state.mouse_left_clicked = false;
        SDL_Event event;
        while (SDL_PollEvent(&event)) 
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                g_state.done = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN)
            {
                switch (event.key.key)
                {
                    case SDLK_ESCAPE:
                    {
                        g_state.done = true;
                    } break;
                    case SDLK_SPACE:
                    {
                        SDL_StartTextInput(g_window);
                    } break;
                    case SDLK_RETURN:
                    {
                        if (SDL_TextInputActive(g_window))
                        {
                            SDL_StopTextInput(g_window);
                            g_state.input[g_state.caret] = '\0';
                            g_state.caret = 0;
                            elog(g_state.input);
                        }
                    } break;
                    case SDLK_BACKSPACE:
                    {
                        if (SDL_TextInputActive(g_window))
                        {
                            if (g_state.caret > 0)
                            {
                                g_state.input[g_state.caret--] = '\0';
                            }
                        }
                    } break;
                    default: {
                    } break;
                }
            }
            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            {
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    g_state.mouse_left_clicked = true;
                }
                if (event.button.button == SDL_BUTTON_RIGHT)
                {
                    g_state.mouse_right_clicked = true;
                }
            }
            if (event.type == SDL_EVENT_TEXT_INPUT)
            {
                if (g_state.caret < MAX_INPUT-1)
                {
                    g_state.input[g_state.caret++] = event.text.text[0];
                    elog(event.text.text);
                    elog_d(g_state.caret);
                }
                else
                {
                    elog("Input full!!");
                }

            }
        }
        SDL_MouseButtonFlags mouse_flags = SDL_GetMouseState(&g_state.mouseX, &g_state.mouseY);

        if (g_state.screen == SCREEN_MAIN_MENU)
        {
            SDL_FPoint mouse_loc = {g_state.mouseX, g_state.mouseY};
            for (int i = 0; i < g_state.main_menu.buttons_count; i++)
            {
                Button* button = &g_state.main_menu.buttons[i];
                if (SDL_PointInRectFloat(&mouse_loc, &button->rect))
                {
                    button->hover = true;
                    if (g_state.mouse_left_clicked)
                    {
                        button->routine((void*)&g_state);
                    }
                }
                else
                {
                    button->hover = false;
                }
            }

            // RENDER BEGIN
            SDL_SetRenderTarget(g_renderer, NULL);
            SDL_SetRenderDrawColorFloat(g_renderer, 0.0f, 0.0f, 0.0f, 1.0f);
            SDL_RenderClear(g_renderer);

            // RENDER LOGO
            TTF_SetTextColorFloat(g_state.main_menu.text_logo,
                                  g_state.main_menu.color_logo.r, g_state.main_menu.color_logo.g,
                                  g_state.main_menu.color_logo.b, g_state.main_menu.color_logo.a);
            TTF_DrawRendererText(g_state.main_menu.text_logo, g_state.main_menu.logo_pos_x, g_state.main_menu.logo_pos_y);

            for (int i = 0; i < g_state.main_menu.buttons_count; i++)
            {
                Button* button = &g_state.main_menu.buttons[i];
                SDL_FColor color;
                if (g_state.main_menu.buttons[i].hover)
                {
                    color = g_state.main_menu.text_colors[COLOR_ON_NOT_HOVER];
                    TTF_SetTextColorFloat(button->rendered_text, color.r, color.g, color.b, color.a);
                    color = g_state.main_menu.text_colors[COLOR_ON_HOVER];
                    SDL_SetRenderDrawColorFloat(g_renderer, color.r, color.g, color.b, color.a);
                }
                else
                {
                    color = g_state.main_menu.text_colors[COLOR_ON_HOVER];
                    TTF_SetTextColorFloat(button->rendered_text, color.r, color.g, color.b, color.a);
                    color = g_state.main_menu.text_colors[COLOR_ON_NOT_HOVER];
                    SDL_SetRenderDrawColorFloat(g_renderer, color.r, color.g, color.b, color.a);
                }
                SDL_RenderFillRect(g_renderer, &button->rect);   
                TTF_DrawRendererText(button->rendered_text, button->rect.x, button->rect.y);
            }
            
            SDL_RenderPresent(g_renderer);
        }
        else if (g_state.screen == SCREEN_LOGIN)
        {
            SDL_FPoint mouse_loc = {g_state.mouseX, g_state.mouseY};
            for (int i = 0; i < g_state.login_menu.buttons_count; i++)
            {
                Button* button = &g_state.login_menu.buttons[i];
                if (SDL_PointInRectFloat(&mouse_loc, &button->rect))
                {
                    button->hover = true;
                    if (g_state.mouse_left_clicked)
                    {
                        button->routine((void*)&g_state);
                    }
                }
                else
                {
                    button->hover = false;
                }
            }

            // INPUT
            if (SDL_PointInRectFloat(&mouse_loc, &g_state.login_menu.input_box_rect))
            {
                g_state.login_menu.input_hover = true;
            }
            else
            {
                g_state.login_menu.input_hover = false;
            }

            // RenderCommand. TODO //
            // Redesing and at least implement the typing :D.
            // alsdo Dimensions cos tam :D

            // RENDER BEGIN
            SDL_SetRenderTarget(g_renderer, NULL);
            SDL_SetRenderDrawColorFloat(g_renderer, 0.0f, 0.0f, 0.0f, 1.0f);
            SDL_RenderClear(g_renderer);

            for (int i = 0; i < g_state.login_menu.buttons_count; i++)
            {
                Button* button = &g_state.login_menu.buttons[i];
                SDL_FColor color;
                if (g_state.login_menu.buttons[i].hover)
                {
                    color = g_state.login_menu.color_on_hover;
                    TTF_SetTextColorFloat(button->rendered_text, color.r, color.g, color.b, color.a);
                    color = g_state.login_menu.color_on_not_hover;
                    SDL_SetRenderDrawColorFloat(g_renderer, color.r, color.g, color.b, color.a);
                }
                else
                {
                    color = g_state.login_menu.color_on_not_hover;
                    TTF_SetTextColorFloat(button->rendered_text, color.r, color.g, color.b, color.a);
                    color = g_state.login_menu.color_on_hover;
                    SDL_SetRenderDrawColorFloat(g_renderer, color.r, color.g, color.b, color.a);
                }
                SDL_RenderFillRect(g_renderer, &button->rect);   
                TTF_DrawRendererText(button->rendered_text, button->rect.x, button->rect.y);
            }

            if (g_state.login_menu.input_hover)
            {
                SDL_SetRenderDrawColorFloat(g_renderer,
                    g_state.login_menu.color_on_hover.r,
                    g_state.login_menu.color_on_hover.g,
                    g_state.login_menu.color_on_hover.b,
                    g_state.login_menu.color_on_hover.r);
            }
            else
            {
                SDL_SetRenderDrawColorFloat(g_renderer,
                    g_state.login_menu.color_on_not_hover.r,
                    g_state.login_menu.color_on_not_hover.g,
                    g_state.login_menu.color_on_not_hover.b,
                    g_state.login_menu.color_on_not_hover.r);
            }
            
            SDL_RenderFillRect(g_renderer, &g_state.login_menu.input_box_rect);
            SDL_FRect rect_inside = {g_state.login_menu.input_box_rect.x+10.0f,
                                     g_state.login_menu.input_box_rect.y+10.0f,
                                     g_state.login_menu.input_box_rect.w-20.0f,
                                    g_state.login_menu.input_box_rect.h-20.0f};
            SDL_FColor BLACK = {0.0f, 0.0f, 0.0f, 1.0f};
            SDL_SetRenderDrawColorFloat(g_renderer, BLACK.r, BLACK.g, BLACK.b, BLACK.a);
            SDL_RenderFillRect(g_renderer, &rect_inside);

            SDL_RenderPresent(g_renderer);
        }

        uint64_t end = SDL_GetTicksNS();
        uint64_t elapsed_ns = end - last;
        float elapsed_sec = elapsed_ns * 1e-9;
        float fps = 1.0 / elapsed_sec; 
//        elog_f(fps);
        last = end;
    }

    sdl_deinitialize();
    return (0);
}



// if (mouseX >= button_quit.rect.x && 
//     mouseX <= button_quit.rect.x+button_quit.rect.w && 
//     mouseY >= button_quit.rect.y &&
//     mouseY <= button_quit.rect.y+button_quit.rect.h)
// {
//     if (mouse_flags & SDL_BUTTON_LEFT)
//     {
//         done = true;
//     }
// } 