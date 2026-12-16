#include <stdio.h>


#define MEBIBYTE(x) 1024*1024*x


int main(void)
{
    printf("%d", MEBIBYTE(1));
    return 0;
}
