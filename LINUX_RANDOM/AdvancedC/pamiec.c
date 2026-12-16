#include <stdlib.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    char string[] = "Hello ziomus";

    memcpy(string, string + 2, 3);
//    memmove(string, string + 6, 6);

    printf("%s", string);


    return 0;
}
