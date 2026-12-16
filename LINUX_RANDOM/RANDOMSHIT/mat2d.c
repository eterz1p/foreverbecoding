#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    int rows;
    int cols;
    int* ptr_to_mat;
    

    printf("%zu", sizeof(long double));

    printf("Enter number of rows: ");
    scanf("%d", &rows); 
    printf("Enter number of cols: ");
    scanf("%d", &cols); 
    
    if ( !rows || !cols ) {
      fprintf(stderr, "Wrong matrix dimenstions!\n");
      return 1;
    }      
    
    ptr_to_mat = malloc(sizeof(int) * (rows * cols));
    memset(ptr_to_mat, 0, (sizeof(int) * (rows * cols)));
    

    for (int i = 0; i < rows; i++)
    {
      for (int j = 0; j < cols; j++)
      {
        *(ptr_to_mat + i * cols + j) = i * cols + j;
      }
    }


    for (int i = 0; i < rows; i++)
    {
      for (int j = 0; j < cols; j++)
      {
        printf("%d ", *(ptr_to_mat + i * cols + j));
      }
      putchar('\n');
    }
    
    free(ptr_to_mat);

    return 0;
}
