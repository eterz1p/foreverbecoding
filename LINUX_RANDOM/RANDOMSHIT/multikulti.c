#include <stdio.h>
#include <stdlib.h>

void print2darray(int* array, int rows, int cols)
{
     for (int i = 0; i < rows; i++) 
        for (int j = 0; j < cols; j++)
            printf("%d", array[i*cols+j]);
}


int main(void)
{
    int array[100] = {0};

    print2darray(array, 10, 10);
    return 0;
}
