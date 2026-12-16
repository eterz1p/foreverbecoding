#include <stdio.h>

#include "file_read.h"

typedef struct {
    int some_param;
    char some_char;
    float some_flaot;
} TestStruct;

int main(void)
{
   TestStruct t = {42, 'A', 3.14f};
    
   printf("Size of TestStruct: %zu bytes\n", sizeof(t));
    
   // Write
   if (write_data_to_file_binary(&t, sizeof(t), "struct_data.bin")) {
        printf("Write successful!\n");
   }
    
    // Read
    TestStruct t2;
    if (read_data_from_file_binary(&t2, "struct_data.bin")) {
        printf("Read successful!\n");
        printf("%d, %c, %f\n", t2.some_param, t2.some_char, t2.some_flaot);
    }
    
    return 0;
}


