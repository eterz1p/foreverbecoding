#include <stdio.h>

int factorial(int x)
{
    if (x == 1 || x == 0) {
        return 1;
    }
    return x * factorial(x - 1);
}

int main(void)
{

    float x = (1.0 + 1.0/2.0 + 1.0/3.0);
    printf("%f, %d", x, factorial(10));
    return 0;
}
