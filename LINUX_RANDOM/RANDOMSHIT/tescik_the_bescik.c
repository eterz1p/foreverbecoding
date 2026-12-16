#include <stdio.h>
int main(void)
{
    char* text = "hello darknes my old friend!";
    char text2[] = "HELLO moje miasto to REDACTED!";

    while (*text2 != '\0') {
        putchar(*text2++);
    }
    

    return 0;
}
