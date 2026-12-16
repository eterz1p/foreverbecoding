#include <stdio.h>
#include <stdlib.h>

#define DUN_SIZE 32

typedef struct {
    float pos[3];
} Marker;

void m_print(Marker m)
{
    printf("%f, %f, %f\n", m.pos[0], m.pos[1], m.pos[2]);
}

int main(void)
{

    Marker m;
    m.pos[0] = 0.0f;
    m.pos[1] = 0.0f;
    m.pos[2] = 1.0f;

    m_print(m);

    for (int row = 0; row < DUN_SIZE; row++) {
        for (int col = 0; col < DUN_SIZE; col++) {
            
            m_print(m);
            m.pos[0] += 1.0f;
            
        }
        m.pos[0] = 0.0f;
        m.pos[2] += 1.0f;
    }

}