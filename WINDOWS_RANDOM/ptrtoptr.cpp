#include "../elog.h"
#include <stdlib.h>

static int g_int = 69;

int some_function_that_does_something_useful(int** x)
{
    elog_p(x);
    elog_p(*x);
    *x = (int*)malloc(sizeof(**x));
    **x = 10;
    return (0);
}

int some_second_function(int** x)
{
    *x = &g_int;
    return (0);
}

int main(void)
{
    int* x;
    elog_p(x);
    some_function_that_does_something_useful(&x);
    elog_d(*x);
    some_second_function(&x);
    elog_d(*x);
    return (0);
}