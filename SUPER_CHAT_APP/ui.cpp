#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>

internal uint32_t id_get_next(void)
{ // single-threaded
    local_persist uint32_t next = 0;
    return next++;
}

#define UI_INVALID_ID (UINT32_MAX)

enum
{
    UI_ELEMENT = 0,
    UI_ELEMENT_TEXT,
    UI_ELEMENT_BUTTON,
    UI_ELEMENT_COUNT
};

struct UiElement
{
    SDL_FRect rect;
    uint32_t id;
    bool_u32 hover;
};

typedef void (*ButtonRoutine)(void* userdata);
struct UiElementButton
{
    UiElement base;
    ButtonRoutine routine;
};

struct UiText
{
    UiElement base;
    TTF_Text* text;
    uint32_t linked_button;
};

#define UI_MENU_MAX_ELEMENTS (32)
struct UiMenu
{
    UiElementButton buttons[UI_MENU_MAX_ELEMENTS];
    UiText          texts[UI_MENU_MAX_ELEMENTS];
    uint32_t        button_count;
    uint32_t        text_count;
};

UiElement ui_create_element(SDL_FRect rect)
{
    UiElement e;
    e.rect = rect;
    e.id = id_get_next();
    e.hover = 0;
    return e;
}

UiElementButton ui_create_button(SDL_FRect rect, ButtonRoutine routine)
{
    UiElementButton btn;
    btn.base = ui_create_element(rect);
    btn.routine = routine;
    return btn;
}

UiText ui_create_text(SDL_FRect rect, TTF_Font* font, const char* str)
{
    UiText t;
    t.base = ui_create_element(rect);
    t.text = TTF_CreateText(g_text_engine, font, str, 0);
    t.linked_button = UI_INVALID_ID;
    return t;
}

uint32_t ui_menu_add_button(UiMenu* menu, SDL_FRect rect, ButtonRoutine routine)
{
    assert(menu);
    if (menu && menu->button_count < UI_MENU_MAX_ELEMENTS)
    {
        menu->buttons[menu->button_count] = ui_create_button(rect, routine);
        uint32_t just_created_button_id = menu->buttons[menu->button_count].base.id;
        menu->button_count++;
        return just_created_button_id;
    }
    return UI_INVALID_ID;
}

uint32_t ui_menu_add_text(UiMenu* menu, SDL_FRect rect, TTF_Font* font, const char* str)
{
    assert(menu);
    if (menu && menu->text_count < UI_MENU_MAX_ELEMENTS)
    {
        menu->texts[menu->text_count] = ui_create_text(rect, font, str);
        uint32_t just_created_text_id = menu->texts[menu->text_count].base.id;
        menu->text_count++;
        return just_created_text_id;
    }
    return UI_INVALID_ID;
}

UiElementButton* ui_get_button_by_id(UiMenu* menu, uint32_t id)
{
    assert(menu);
    for (int i = 0; i < menu->button_count; i++)
    {
        if (menu->buttons[i].base.id == id)
        {
            return &menu->buttons[i];
        }
    }
    return NULL;
}

UiText* ui_get_text_by_id(UiMenu* menu, uint32_t id)
{
    assert(menu);
    for (int i = 0; i < menu->text_count; i++)
    {
        if (menu->texts[i].base.id == id)
        {
            return &menu->texts[i];
        }
    }
    return NULL;
}

bool_u32 ui_text_is_linked_to_button(UiText* text)
{
    assert(text);
    return (text->linked_button != UI_INVALID_ID);
} 

int ui_link_button_and_text(UiMenu* menu, uint32_t id_button, uint32_t id_text)
{
    assert(menu);
    if (menu)
    {
        UiElementButton* button_to_link = NULL;
        UiText* text_to_link = NULL;

        button_to_link = ui_get_button_by_id(menu, id_button);
        text_to_link = ui_get_text_by_id(menu, id_text);

        if (button_to_link && text_to_link)
        {
            text_to_link->linked_button = button_to_link->base.id;
            return (0);
        }
        else
        {
            return (1);
        }

    }
    return (1);
}

uint32_t ui_create_button_with_text(UiMenu* menu, SDL_FRect rect, TTF_Font* font, const char* str, ButtonRoutine routine)
{
    assert(menu);
    uint32_t btn_id = ui_menu_add_button(menu, rect, routine);
    uint32_t txt_id = ui_menu_add_text(menu, rect, font, str);
    ui_link_button_and_text(menu, btn_id, txt_id);
    return btn_id; 
}
// #define MAX_INPUT (32)
// struct UiElementTextBox
// {
//     UiElement base;   
//     TTF_Text* rendered_text;
//     char input[MAX_INPUT];
//     uint32_t caret;
// };