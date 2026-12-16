#include "platform_sdl.cpp"
#include "render.cpp"
#include "ui.cpp"

#include <enet/enet.h>

#define APP_NAME "Super Chat App."
#define APP_COLOR_PRIMARY SDL_FColor{0.2f, 1.0f, 0.5f, 1.0f}
#define APP_COLOR_SECONDARY SDL_FColor{1.0f, 0.0f, 1.0f, 1.0f}
#define APP_BUTTON_WIDTH (300.0f)
#define APP_BUTTON_HEIGHT (100.0f)

enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_CONNECT,
    SCREEN_CHAT,
    SCREEN_COUNT
};

struct InputState
{
    bool_u32 button_esc_pressed;
    bool_u32 button_bckspace_pressed;
    bool_u32 button_enter_pressed;

    bool_u32 mouse_right_clicked; 
    bool_u32 mouse_left_clicked; 
    f32 mouseX;
    f32 mouseY;
};

struct MultiState
{
    bool_u32 networking_working;
    ENetHost* client;
    ENetPeer* peer;
};

#define MAX_INPUT_IP (32)
struct AppState 
{
    char text_input_data[MAX_INPUT_IP];
    TTF_Text* text_input_texture;
    bool_u32 text_texture_needs_updating;
    bool_u32 text_input_focus;
    uint32_t text_input_caret;

    MultiState multiplayer;

    UiMenu main;
    UiMenu connect;
    UiMenu chat;
    InputState input;
    uint32_t screen;
    uint32_t prev_screen;
    bool_u32 done;
};

internal void app_loose_input_focus(AppState* state)
{
    if (state->text_input_focus)
    {
        elog("[INFO]: Lost input focus");
        SDL_StopTextInput(g_window);
        state->text_input_focus = 0;
    }
}


internal void routine_connect(void* data)
{
    AppState* state = (AppState*)data;
    app_loose_input_focus(state);

    const char* str = "Log me in";
    elog(str);
}

internal void routine_quit(void* data)
{
    AppState* state = (AppState*)data;
    state->done = 1;
}

internal void routine_input_text(void* data)
{
    AppState* state = (AppState*)data;
    if (!state->text_input_focus)
    {
        SDL_StartTextInput(g_window);
        state->text_input_focus = 1;
    }
}

internal void routine_screen_connect(void* data)
{
    AppState* state = (AppState*)data;
    // lazy loading
    if (!state->text_input_texture)
    {
        const char buffer[] = "192.168.1.77";
        state->text_input_caret = (sizeof(buffer)/sizeof(char) - 1);
        strncpy(state->text_input_data, buffer, sizeof(buffer));
        state->text_input_texture = TTF_CreateText(g_text_engine, g_iosevka_32, state->text_input_data, 0);
        assert(state->text_input_texture);
    }
    state->prev_screen = state->screen;
    state->screen = SCREEN_CONNECT;
}

internal void routine_back(void* data)
{
    AppState* state = (AppState*)data;
    app_loose_input_focus(state);

    int prev_cache_screen = state->prev_screen; 
    state->prev_screen = state->screen;
    state->screen = prev_cache_screen;
}

global SDL_FRect rect_logo_pos;


int start_app(AppState* app)
{
    assert(app);

    if (enet_initialize() > 0) 
    {
        elog("[ENET]: Enet initialization!");
        elog("[INFO]: Continnuing without multi support");
    }
    else
    {
        elog("[ENET]: Successs initialization");
        atexit(enet_deinitialize);

        app->multiplayer.client = enet_host_create(NULL, 1, 2, 0, 0);
        if (!app->multiplayer.client)
        {
            elog("[ENET]: Client creation failed!");
            app->multiplayer.networking_working = 0;
        } 
        else
        {
            elog("[ENET]: Client created successfully!");
            app->multiplayer.networking_working = 1;
        }
    }

    SDL_FPoint wnd_center = get_window_center();
    const float button_width = 200.0f;
    const float button_height = 100.0f;
    const float button_gap = 15.0f;
    // MAIN MENU
    {
        SDL_FPoint text_dims = get_text_dimesnions(g_iosevka_64, APP_NAME); 
        SDL_FRect rect_logo = {wnd_center.x-text_dims.x/2, (wnd_center.y-text_dims.y/2)-2*text_dims.y, text_dims.x, text_dims.y};
        rect_logo_pos = rect_logo;
        SDL_FRect rect_start ={wnd_center.x-button_width/2, wnd_center.y-button_height/2, button_width, button_height};
        SDL_FRect rect_quit = {wnd_center.x-button_width/2, (wnd_center.y-button_height/2)+button_height+button_gap, button_width, button_height};

        ui_menu_add_text(&app->main, rect_logo, g_iosevka_64, APP_NAME);
        ui_create_button_with_text(&app->main, rect_start, g_iosevka_32, "Start", routine_screen_connect);
        ui_create_button_with_text(&app->main, rect_quit, g_iosevka_32, "Quit", routine_quit);
    }
    // CONNECT
    {
        SDL_FRect rect_connect ={wnd_center.x-button_width/2, wnd_center.y-button_height/2, button_width, button_height};
        SDL_FRect rect_quit = {wnd_center.x-button_width/2, (wnd_center.y-button_height/2)+button_height+button_gap, button_width, button_height};

        ui_menu_add_button(&app->connect, rect_logo_pos, routine_input_text);
        ui_create_button_with_text(&app->connect, rect_connect, g_iosevka_32, "Connect", routine_connect);
        ui_create_button_with_text(&app->connect, rect_quit, g_iosevka_32, "Back", routine_back);
    }
    // CHAT
    {

    }
    return (1);
}

internal void app_update_buttons(AppState* app, UiMenu* menu, InputState* input)
{
    assert(app);
    assert(menu);
    assert(input);
    SDL_FPoint mouse_pos = {input->mouseX, input->mouseY};
    for (int i = 0; i < menu->button_count; i++)
    {
        UiElementButton* button = &menu->buttons[i];
        button->base.hover = 0;
        if (SDL_PointInRectFloat(&mouse_pos, &button->base.rect))
        {
            button->base.hover = 1;
            if (input->mouse_left_clicked)
            {
                if (button->routine)
                {
                    button->routine(app);
                }
            }
        }
    }
}

internal void app_draw_buttons(UiMenu* menu)
{
    assert(menu);
    for (int i = 0; i < menu->button_count; i++)
    {
        UiElementButton* button = &menu->buttons[i];
        render_rect(button->base.rect, button->base.hover ? APP_COLOR_SECONDARY : APP_COLOR_PRIMARY);
    }
}

internal void app_draw_texts(UiMenu* menu)
{
    assert(menu);
    for (int i = 0; i < menu->text_count; i++)
    {
        UiText* uitext = &menu->texts[i];
        SDL_FColor color = APP_COLOR_PRIMARY;
        if (ui_text_is_linked_to_button(uitext))
        {
            UiElementButton* linked_button = ui_get_button_by_id(menu, uitext->linked_button);
            bool_u32 hovered = linked_button->base.hover;
            color = hovered ? APP_COLOR_PRIMARY : APP_COLOR_SECONDARY;
        }
        render_text(uitext->text, uitext->base.rect.x, uitext->base.rect.y, color);
    }
}

int app_update(AppState* app, f32 dt)
{
    assert(app);

    SDL_FPoint mouse_pos = {app->input.mouseX, app->input.mouseY};
    switch (app->screen)
    {
        case SCREEN_MAIN_MENU:
        {
            app_update_buttons(app, &app->main, &app->input);
            app_draw_buttons(&app->main);
            app_draw_texts(&app->main);
        } break;
        case SCREEN_CONNECT:
        {   
            // update
            app_update_buttons(app, &app->connect, &app->input);

            if (app->input.button_esc_pressed)            
            {
                app_loose_input_focus(app);
            }

            if (app->input.button_enter_pressed)
            {
                ENetAddress address;
                enet_address_set_host(&address, app->text_input_data);
                address.port = 1234;

                if (!app->multiplayer.peer)
                {
                    app->multiplayer.peer = enet_host_connect(app->multiplayer.client, &address, 2, 0); 

                    if (!app->multiplayer.peer)
                    {
                        elog("NO PEER");
                    }
                    else
                    {
                        elog("PEER");
                    }
                }
                /* Wait up to 5 seconds for the connection attempt to succeed. */

                ENetEvent event;
                if (enet_host_service (app->multiplayer.client, &event, 5000) > 0 &&
                    event.type == ENET_EVENT_TYPE_CONNECT)
                {
                    elog("CONNECTED!");
                    elog_d(app->multiplayer.peer->address.port);
                }
                else
                {
                    enet_peer_reset(app->multiplayer.peer);
                    elog("Connection failed!");
                }

            }

            if (app->text_input_focus)
            {
                if (app->input.button_bckspace_pressed)
                {
                    if (app->text_input_caret > 0)
                    {
                        app->text_input_data[--app->text_input_caret] = '\0';
                        app->text_texture_needs_updating = 1;
                    }
                }

                elog(app->text_input_data);
                elog_d(strlen(app->text_input_data));
            }

            if (app->text_texture_needs_updating)
            {
                elog("TEXTURE UPDATED");
                TTF_SetTextString(app->text_input_texture, app->text_input_data, 0);
                app->text_texture_needs_updating = 0;
            }
            
            // messy draw
            app_draw_buttons(&app->connect);
            SDL_FRect rect_black_tape = {rect_logo_pos.x + 10.0f, rect_logo_pos.y + 10.0f, rect_logo_pos.w - 20.0f, rect_logo_pos.h - 20.0f};
            render_rect(rect_black_tape, SDL_FColor{0.0f, 0.0f, 0.0f, 1.0f});
            if (app->text_input_focus)
            {
                SDL_FPoint text_dims = get_text_dimesnions(g_iosevka_32, app->text_input_data);
                SDL_FRect caret = {rect_black_tape.x+4.0f+text_dims.x, rect_black_tape.y+10.0f, 15.0f, 40.0f};
                render_rect(caret, APP_COLOR_PRIMARY);
            }
            render_text(app->text_input_texture, rect_black_tape.x, rect_black_tape.y+7.0f, APP_COLOR_PRIMARY);
            app_draw_texts(&app->connect);
        } break;
        case SCREEN_CHAT:
        {   
        } break;
        default: {   
        } break;
    }
      
    if (app->done)
    {
        return (1);
    }
    return (0);
}

void end_app(AppState* app)
{
    assert(app);
    if (app->multiplayer.networking_working && app->multiplayer.client)
    {
        enet_host_destroy(app->multiplayer.client);
        elog("[ENET]: Client destroyed");
        elog("[INFO]: App deinitialized");
    }
}

int main(void)
{
    if (sdl_initialize() == 0)
    {
        elog("[SUCCESS]: SDL initialized!");
        AppState app = {};
        if (start_app(&app))
        {
            elog("[SUCCESS]: App initialized!");

            SDL_MouseButtonFlags mouse_flags;
            f32 delta_time = 0.0f;
            g_running = 1;
            uint64_t last = SDL_GetTicksNS();
            while (g_running)
            {
                memset(&app.input, 0, sizeof(InputState));
                SDL_Event event;
                while (SDL_PollEvent(&event))
                {
                    if (event.type == SDL_EVENT_QUIT)
                    {      
                        g_running = 0;
                    }

                    if (event.type == SDL_EVENT_KEY_DOWN)
                    {
                        if (event.key.key == SDLK_ESCAPE)
                        {
                            app.input.button_esc_pressed = 1;
                        }

                        if (event.key.key == SDLK_BACKSPACE)
                        {
                            app.input.button_bckspace_pressed = 1;
                        }

                        if (event.key.key == SDLK_RETURN)
                        {
                            app.input.button_enter_pressed = 1;
                        }
                    }

                    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
                    {
                        if (event.button.button == SDL_BUTTON_LEFT)
                        {
                            app.input.mouse_left_clicked = 1;
                        }
                        if (event.button.button == SDL_BUTTON_RIGHT)
                        {
                            app.input.mouse_right_clicked = 1;
                        }
                    }

                    if (event.type == SDL_EVENT_TEXT_INPUT)
                    {
                        if (app.text_input_caret < MAX_INPUT_IP-1)
                        {
                            app.text_input_data[app.text_input_caret++] = event.text.text[0];
                            app.text_texture_needs_updating = 1;
                            elog(event.text.text);
                            elog_d(app.text_input_caret);
                        }
                        else
                        {
                            elog("[INFO]: Input full!");
                        }
                    }
                }
                mouse_flags = SDL_GetMouseState(&app.input.mouseX, &app.input.mouseY);

                if (app_update(&app, delta_time) == 1)
                {
                    elog("[INFO]: Bye!");
                    g_running = 0;
                }
                render_flush();

                uint64_t end = SDL_GetTicksNS();
                uint64_t elapsed_ns = end - last;
                delta_time = elapsed_ns * 1e-9;
                f32 fps = 1.0f / delta_time; 
                //elog_f(fps);
                last = end;
            }
            end_app(&app);
            sdl_deinitialize();
            return(0);
        }
        else
        {
            elog("[FAILED]: Could not start the app!");
            return (1);
        }
    }
    else
    {
        elog("[FAILED]: SDL failed to initialize!");
        return (1);
    }
}
