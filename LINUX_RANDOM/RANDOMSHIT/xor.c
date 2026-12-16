#include <stdio.h>
#include <stdint.h>

// XOR
// 0 | 0 = 0
// 1 | 0 = 1
// 0 | 1 = 1
// 1 | 1 = 0

// OR
// 0 | 0 = 0
// 1 | 0 = 1
// 0 | 1 = 1
// 1 | 1 = 1

int nums[] = {1,2,3,4,5,6,3,8,9,10};

const char* message = "Hello, world!";
uint8_t key[] = {34, 23, 23, 12, 43, 65, 56, 32, 54, 12, 44, 23, 21};

int main(void)
{
    for (int i = 1; i < 11; i++) {
        nums[i-1] ^= i; 
    }

    for (int i = 0; i < 10; i++) {
        printf("[%d]",nums[i]);
    }
        
    putchar('\n');


    uint8_t smol_a = 97; //01100001  
    uint8_t big_a = 65;  //01000001           
    
    printf("%c\n", ( smol_a^(1 << 5) ));
    
    char krypta[14] = {0};


    for (int i = 0; i < 13; i++) {
        krypta[i] = message[i] ^ key[i];
    } 
    krypta[13] = '\0';
    
    for (int i = 0; i < 13; i++) {
        printf("%c", krypta[i]);
    }    
    

    putchar('\n');
    
     for (int i = 0; i < 13; i++) {
         printf("%c", (krypta[i]^key[i]));
     }
    
     putchar('\n');
    
    return 0;
}
