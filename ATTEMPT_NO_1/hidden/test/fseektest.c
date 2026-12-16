#include <stdlib.h>
#include <stdio.h>

int main(void)
{

    FILE* f = fopen("hello.txt", "rb");
    if (!f) {
        return 1;
    }

    fseek(f, 0L, SEEK_END);
    long size = ftell(f);
    fseek(f, 0L, SEEK_SET);

    printf("%ld", size);

    return 0;
}
