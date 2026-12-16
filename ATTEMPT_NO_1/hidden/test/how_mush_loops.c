#include <stdio.h>

int main(void)
{
    int x = 0;
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 9; j++) {
            for (int k = 0; k < 2; k++) {
                x++;
            }
        }
    }

    printf("X: %d, TOTAL: %d\n", x, x*3);

    return 0;
}
