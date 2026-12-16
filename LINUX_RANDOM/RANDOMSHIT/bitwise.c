#include <stdio.h>

void print_bits(unsigned int n) {
    for (int i = sizeof(n)*8 - 1; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
}

int main(void)
{
    int x = 14;
    int y = 4;
    
    unsigned int z = 0;

    print_bits(z);
    z  = ~z; 
    
    print_bits(z);
printf("%x %x %x %x\n", 64206, 10, 2989, 49374);
    printf("Z=%d\n", z);

    return 0;
}
