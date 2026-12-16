#include "base/base_raw.h"
#include "base/base_types.h"
#include "base/base_memory.h"
#include <assert.h>

// enum
// {
//     eKEYBOARD_W = 0,
//     eKEYBOARD_S,
//     eKEYBOARD_A,
//     eKEYBOARD_D,
//     eKEYBOARD_SPACE,
//     eKEYBOARD_COUNT
// };

// enum
// {
//     eMOUSE_LEFT = 0,
//     eMOUSE_RIGHT,

//     eMOUSE_COUNT,
// }

// struct Input
// {
//     bool_u32 keyboard_buttons_pressed[eKEYBOARD_COUNT];

//     bool_u32 mouse_buttons_pressed[eMOUSE_COUNT];
//     float32 mouse_x;
//     float32 mouse_y;
// };