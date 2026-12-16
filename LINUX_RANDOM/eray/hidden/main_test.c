// KEY_ENTER           = 257,      // Key: Enter
   // KEY_BACKSPACE       = 259,      // Key: Backspace
// //  KEY_LEFT_SHIFT      = 340,      // Key: Shift left
//     KEY_LEFT_CONTROL    = 341,      // Key: Control left
//     KEY_LEFT_ALT        = 342,      // Key: Alt left
//     KEY_RIGHT_SHIFT     = 344,      // Key: Shift right
//     KEY_RIGHT_CONTROL   = 345,      // Key: Control right
    //KEY_RIGHT_ALT       = 346,      // Key: Alt right

#include <stdio.h>
int main(void)
{
    const int array[] = {257, 259, 340, 341, 342, 344, 345, 346};
    
    for (int i = 0; i < 8; i++) {
        printf("%d\n", (array[i] & 0xf));
    }

    return 0;
}
