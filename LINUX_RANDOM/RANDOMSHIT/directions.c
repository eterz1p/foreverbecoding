#include <stdio.h>

typedef float vec3[3];

float vec3_dot(vec3 v1, vec3 v2)
{
    return v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2];
}

float minf(float f1, float f2)
{
    return f1 > f2 ? f2 : f1;
}

float maxf(float f1, float f2)
{
    return f1 > f2 ? f1 : f2;
}

int main(void)
{
    vec3 v1 = {1, 0, 0};
    vec3 v2 = {-1, 0, 0};

   // printf("%f", vec3_dot(v1, v2));

    printf("%f", minf(2.0f, 2.00002f)); 

    return 0;
}
