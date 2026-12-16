#include <stdio.h>
#include "base_dep.h"
#include "OTHER/elog.h"
int main(void)
{

    u8* a = malloc(16);
    u8* b = malloc(16);
    
    int y = *(int*)b; 
    elog_d(y);


    return (0);
}