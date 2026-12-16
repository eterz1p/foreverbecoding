#include "base_raw.h"
#include "base_dep.h"
typedef enum
{
    BUTTON_ENTER = 0,
    BUTTON_ESCAPE,
    BUTTON_GRAVE,
    BUTTON_TAB,
    BUTTON_SPACE,

    BUTTON_Q,
    BUTTON_W,
    BUTTON_E,
    BUTTON_R,
    BUTTON_T,
    BUTTON_Y,

    BUTTON_0,
    BUTTON_1,
    BUTTON_2,
    BUTTON_3,
    BUTTON_4,
    BUTTON_5,
    BUTTON_6,
    BUTTON_7,
    BUTTON_8,
    BUTTON_9,

    BUTTON_NUM_1,
    BUTTON_NUM_2,
    BUTTON_NUM_3,
    BUTTON_NUM_4,
    BUTTON_NUM_5,
    BUTTON_NUM_6,
    BUTTON_NUM_7,
    BUTTON_NUM_8,
    BUTTON_NUM_9,
    BUTTON_NUM_0,

    BUTTON_COUNT
} Button;

typedef struct {
    bool keys_pressed[BUTTON_COUNT];
    bool keys_released[BUTTON_COUNT];
    bool keys_held[BUTTON_COUNT];
} Input;

Input g_input;

internal inline bool input_is_key_pressed(Button button)
{
    return g_input.keys_pressed[button];
}

internal inline bool input_is_key_released(Button button)
{
    return g_input.keys_released[button];
}

internal inline bool input_is_key_held(Button button)
{
    return g_input.keys_held[button];
}

internal inline void input_zero_out(void)
{
    MEMZERO(g_input);
}