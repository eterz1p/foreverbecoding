#include <stdio.h>
#include <stdbool.h>

int g_test = 1;  

bool test_return(void)
{
    return g_test;
}

int main(void)
{
    if (test_return()) {
        printf("%s", "TRUE");
    }
    else
    {
        printf("%s", "FALSE");
    }
    
    
    return 0;
}
