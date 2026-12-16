#include "stdio.h"
#include "base/base_math.h"

int main(void)
{
    mat4x4_f32 m;

    m.mm[0][0] = 0.0f;
    m.mm[0][1] = 1.0f;
    m.mm[0][2] = 2.0f;
    m.mm[0][3] = 3.0f;

    m.mm[1][0] = 4.0f;
    m.mm[1][1] = 5.0f;
    m.mm[1][2] = 6.0f;
    m.mm[1][3] = 7.0f;

    m.mm[2][0] = 8.0f;
    m.mm[2][1] = 9.0f;
    m.mm[2][2] = 10.0f;
    m.mm[2][3] = 11.0f;

    m.mm[3][0] = 12.0f;
    m.mm[3][1] = 13.0f;
    m.mm[3][2] = 14.0f;

    mat4x4_f32_identity(&m);

    m.mm[0][0] = 1.0f;
    m.mm[0][1] = 0.0f;
    m.mm[0][2] = 2.0f;
    m.mm[0][3] = 0.0f;

    m.mm[1][0] = 0.0f;
    m.mm[1][1] = 1.0f;
    m.mm[1][2] = 0.0f;
    m.mm[1][3] = 0.0f;

    m.mm[2][0] = 0.0f;
    m.mm[2][1] = 0.0f;
    m.mm[2][2] = 1.0f;
    m.mm[2][3] = 0.0f;

    m.mm[3][0] = 0.0f;
    m.mm[3][1] = 0.0f;
    m.mm[3][2] = 0.0f;
    m.mm[3][3] = 1.0f;

    return (0);
}


