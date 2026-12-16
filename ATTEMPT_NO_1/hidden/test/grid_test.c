#include <stdio.h>


float data[7398];

void generate_debug_grid_vertices(float* data)
{
    int idx = 0;

    for (int y = 0; y < 64; y++) {
        for (int z = 0; z < 9; z++) {

            data[idx+0] = 0.0f;
            data[idx+1] = (float)y;
            data[idx+2] = (float)z; 

            data[idx+3] = 8.0f; 
            data[idx+4] = (float)y;
            data[idx+5] = (float)z;

            idx += 6;
        }
    }

    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 9; x++) {

            data[idx+0] = (float)x;
            data[idx+1] = (float)y;
            data[idx+2] = 0.0f;

            data[idx+3] = (float)x;
            data[idx+4] = (float)y;
            data[idx+5] = 8.0f;

            idx += 6;
        }
    }

    for (int x = 0; x < 9; x++) {
        for (int z = 0; z < 9; z++) {

            data[idx+0] = (float)x;
            data[idx+1] = 0.0f;
            data[idx+2] = (float)z;

            data[idx+3] = (float)x;
            data[idx+4] = 63.0f;
            data[idx+5] = (float)z;

            idx += 6;
        }
    }
}

int main(void)
{
    int idx = 0;
    int counter = 0;

    for (int y = 0; y < 64; y++) {
        for (int z = 0; z < 9; z++) {

            data[idx+0] = 0.0f;
            data[idx+1] = (float)y;
            data[idx+2] = (float)z; 

            data[idx+3] = 8.0f; 
            data[idx+4] = (float)y;
            data[idx+5] = (float)z;

            idx += 6;
            counter++;
        }
    }

    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 9; x++) {

            data[idx+0] = (float)x;
            data[idx+1] = (float)y;
            data[idx+2] = 0.0f;

            data[idx+3] = (float)x;
            data[idx+4] = (float)y;
            data[idx+5] = 8.0f;

            idx += 6;
            counter++;
        }
    }

    for (int x = 0; x < 9; x++) {
        for (int z = 0; z < 9; z++) {

            data[idx+0] = (float)x;
            data[idx+1] = 0.0f;
            data[idx+2] = (float)z;

            data[idx+3] = (float)x;
            data[idx+4] = 63.0f;
            data[idx+5] = (float)z;

            idx += 6;
            counter++;
        }
    }



    for (int i = 0; i < 7398; i+=3) 
        printf("%f, %f, %f\n", data[i], data[i+1], data[i+2]);

    printf("TOTAL FLOATS: %d\n", counter*6);
    printf("TOTAL BYTES: %d\n", counter*6*4);

    return 0;
}

#if 0
int main(void)
{
    int x = 0;
    int y = 0;
    int z = 0;

    int counter = 0;
    for (int outer = 0; outer < 64; outer++) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 2; j++) {
                
                // printf("%d, %d, %d\n", x, y, z);
                data[counter+0] = (float)x;
                data[counter+1] = (float)y;
                data[counter+2] = (float)z;

                x += 8;
                counter += 3; // 3 floats per vertex
            }
            x = 0;
            z++;
        }
        z = 0;
        y++;
    }

    for (int i = 0; i < 1024*10; i+=3) 
        printf("%f, %f, %f\n", data[i], data[i+1], data[i+2]);

    return 0;
}
#endif
