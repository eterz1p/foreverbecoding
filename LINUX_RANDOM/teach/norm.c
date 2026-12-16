#include <stdio.h>


#define norm(value, min, max) (((value) - (min)) / ((max) - (min)))
#define lerp(norm, min, max) (((max) - (min)) * (norm) + (min))
// MAP is thre combianation of norm and lerp.
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))
#define clamp(val, lo, hi) (min(max((x), (lo)), (hi)))


int main(void)
{
    printf("[NORM: %f]\n", norm(70.0f, 10.0f, 100.0f));
    printf("[LERP: %f]\n", lerp(0.37f, 100.0f, 450.0f));
    printf("[MIN: %d]\n", min(1, 5));
    printf("[MAX: %d]\n", max(1, 5));

    printf("[CLAMP: %d]\n",min(max(0, 1), 10));
    return 0;
}
