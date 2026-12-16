#include <stdio.h>
#include <stdint.h>
int main(void)
{
    
    uint32_t little = 0x11223344;
    uint32_t big = 0;
    
    big |= (little >> 24);
    big |= ((little >> 8) & 0x0000ff00);
    big |= ((little << 8) & 0x00ff0000);
    big |= ((little << 24) & 0xff000000);

    unsigned char* bytes = (unsigned char*)&big;
    
    printf("%X, %X, %X, %X\n", bytes[0], bytes[1], bytes[2], bytes[3]);
    
    printf("[%d]", big);
   

    return 0;
}
