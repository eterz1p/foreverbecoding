#include <stdio.h>

typedef int ivec2[2];

#define IVEC2_ADD(v1, v2, result) do { \
    result[0] = v1[0] + v2[0];         \
    result[1] = v1[1] + v2[1];         \
} while (0)

#define IVEC2_SUB(v1, v2, result) do { \
    result[0] = v1[0] - v2[0];         \
    result[1] = v1[1] - v2[1];         \
} while (0)

#define IVEC2_MUL(v1, v2, result) do { \
    result[0] = v1[0] * v2[0];         \
    result[1] = v1[1] * v2[1];         \
} while (0)

#define IVEC2_DIV(v1, v2, result) do { \
    result[0] = v1[0] \ v2[0];         \
    result[1] = v1[1] \ v2[1];         \
} while (0)

int main(void)
{
    ivec2 a = {1, 2};
    ivec2 b = {3, 4};
    ivec2 c;
    
    IVEC2_ADD(a, b, c);
    
    printf("Result: {%d, %d}\n", c[0], c[1]);
    
    return 0;
}

