#include <stdio.h>

struct foo {
    char a;
    int b;
};

int main(void)
{
    struct foo x = {0x12, 0x12345678};
    struct foo y;

    unsigned char *p = (unsigned char *)&x;
    unsigned char *pp = (unsigned char *)&y;

    for (size_t i = 0; i < sizeof x; i++) {
        printf("%02X\n", p[i]);
    }

    putchar('\n');

    for (size_t i = 0; i < sizeof(struct foo); i++)
    {
       pp[i] = p[i]; 
    }

     for (size_t i = 0; i < sizeof x; i++) {
        printf("%02X\n", pp[i]);
    } 


}
