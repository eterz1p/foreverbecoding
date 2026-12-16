#ifndef ETER_INPUT_H_
#define ETER_INPUT_H_

#include "base_dep.h"

// PLATFORM INDEPENDENT INPUT.

typedef enum
{
    BUTTON_ARROW_LEFT,
    BUTTON_ARROW_UP,
    BUTTON_ARROW_RIGHT,
    BUTTON_ARROW_DOWN,

    BUTTON_SPACE,
    BUTTON_ESCAPE,
    BUTTON_TILDE,
    BUTTON_BACKSPACE,
    BUTTON_TAB,
    BUTTON_RETURN,
    BUTTON_SHIFT,
    BUTTON_CONTROL,
    BUTTON_ALT,

    BUTTON_F1, BUTTON_F2, BUTTON_F3, BUTTON_F4, BUTTON_F5, BUTTON_F6,
    BUTTON_F7, BUTTON_F8, BUTTON_F9, BUTTON_F10, BUTTON_F11, BUTTON_F12,

    BUTTON_0, BUTTON_1, BUTTON_2, BUTTON_3, BUTTON_4,
    BUTTON_5, BUTTON_6, BUTTON_7, BUTTON_8, BUTTON_9,

    BUTTON_A, BUTTON_B, BUTTON_C, BUTTON_D, BUTTON_E, BUTTON_F, BUTTON_G,
    BUTTON_H, BUTTON_I, BUTTON_J, BUTTON_K, BUTTON_L, BUTTON_M, BUTTON_N,
    BUTTON_O, BUTTON_P, BUTTON_Q, BUTTON_R, BUTTON_S, BUTTON_T, BUTTON_U,
    BUTTON_V, BUTTON_W, BUTTON_X, BUTTON_Y, BUTTON_Z,

    BUTTON_COUNT
} kb_button;

typedef struct {
    b8 buttons_down[BUTTON_COUNT];
    b8 buttons_held[BUTTON_COUNT];
    b8 buttons_up[BUTTON_COUNT];
} Keyboard;

typedef struct {
    int xd;
} Mouse;

typedef struct {
    Keyboard kb;
    Mouse mouse;
} EterInput; 

extern EterInput gEterInput;
b8 einput_IsButtonPressed(kb_button button);
b8 einput_IsButtonHeld(kb_button button);
b8 einput_IsButtonReleased(kb_button button);
void einput_WipeKeyboardState(void);

#endif /* ETER_INPUT_H_ */