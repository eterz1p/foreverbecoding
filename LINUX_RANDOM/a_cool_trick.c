
// thanks nkulear
#define NK_MIN(a,b) ((a) < (b) ? (a) : (b))
#define NK_MAX(a,b) ((a) < (b) ? (b) : (a))
#define NK_CLAMP(i,v,x) (NK_MAX(NK_MIN(v,x), i))

#include <stdio.h>
int main(void)
{
    printf("%d", 1<<12);
    return 0;
}
