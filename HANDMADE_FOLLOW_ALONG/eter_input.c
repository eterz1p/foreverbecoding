#include "eter_input.h"
#include "base_raw.h"
#include "base_dep.h"

#include <string.h>

EterInput gEterInput;

b8 einput_IsButtonPressed(kb_button button)
{
    return gEterInput.kb.buttons_down[button];
}

b8 einput_IsButtonHeld(kb_button button)
{
    if (gEterInput.kb.buttons_down[button]) {
        return b8_TRUE;
    }    
    return gEterInput.kb.buttons_held[button];
}

b8 einput_IsButtonReleased(kb_button button)
{
    return gEterInput.kb.buttons_up[button];
}

void einput_WipeKeyboardState(void)
{
    MEMZERO(gEterInput.kb);
}

// Thanks claude for typing this out for me xD
internal const char* kb_button_to_string(kb_button button)
{
    switch (button)
    {
        case BUTTON_ARROW_LEFT:  return "ARROW_LEFT";
        case BUTTON_ARROW_UP:    return "ARROW_UP";
        case BUTTON_ARROW_RIGHT: return "ARROW_RIGHT";
        case BUTTON_ARROW_DOWN:  return "ARROW_DOWN";
        case BUTTON_SPACE:       return "SPACE";
        case BUTTON_ESCAPE:      return "ESCAPE";
        case BUTTON_TILDE:       return "TILDE";
        case BUTTON_BACKSPACE:   return "BACKSPACE";
        case BUTTON_TAB:         return "TAB";
        case BUTTON_RETURN:      return "RETURN";
        case BUTTON_SHIFT:       return "SHIFT";
        case BUTTON_CONTROL:     return "CONTROL";
        case BUTTON_ALT:         return "ALT";
        case BUTTON_F1:          return "F1";
        case BUTTON_F2:          return "F2";
        case BUTTON_F3:          return "F3";
        case BUTTON_F4:          return "F4";
        case BUTTON_F5:          return "F5";
        case BUTTON_F6:          return "F6";
        case BUTTON_F7:          return "F7";
        case BUTTON_F8:          return "F8";
        case BUTTON_F9:          return "F9";
        case BUTTON_F10:         return "F10";
        case BUTTON_F11:         return "F11";
        case BUTTON_F12:         return "F12";
        case BUTTON_0:           return "0";
        case BUTTON_1:           return "1";
        case BUTTON_2:           return "2";
        case BUTTON_3:           return "3";
        case BUTTON_4:           return "4";
        case BUTTON_5:           return "5";
        case BUTTON_6:           return "6";
        case BUTTON_7:           return "7";
        case BUTTON_8:           return "8";
        case BUTTON_9:           return "9";
        case BUTTON_A:           return "A";
        case BUTTON_B:           return "B";
        case BUTTON_C:           return "C";
        case BUTTON_D:           return "D";
        case BUTTON_E:           return "E";
        case BUTTON_F:           return "F";
        case BUTTON_G:           return "G";
        case BUTTON_H:           return "H";
        case BUTTON_I:           return "I";
        case BUTTON_J:           return "J";
        case BUTTON_K:           return "K";
        case BUTTON_L:           return "L";
        case BUTTON_M:           return "M";
        case BUTTON_N:           return "N";
        case BUTTON_O:           return "O";
        case BUTTON_P:           return "P";
        case BUTTON_Q:           return "Q";
        case BUTTON_R:           return "R";
        case BUTTON_S:           return "S";
        case BUTTON_T:           return "T";
        case BUTTON_U:           return "U";
        case BUTTON_V:           return "V";
        case BUTTON_W:           return "W";
        case BUTTON_X:           return "X";
        case BUTTON_Y:           return "Y";
        case BUTTON_Z:           return "Z";
        case BUTTON_COUNT:       return "BUTTON_COUNT";
        default:                 return "UNKNOWN";
    }
}