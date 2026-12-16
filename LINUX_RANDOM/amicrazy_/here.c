#include <stdio.h>
#include <stdbool.h>

typedef enum {
    PIERWSZY,
    DRUGI,
    TRZECI,
    COUNT
} Aktjony;

typedef struct s_my_pod {
    bool mojeboole[COUNT];    
} MyPod;

static MyPod my_pod =  {
    .mojeboole = {0},
};

int main(void)
{
    printf("%d\n", my_pod.mojeboole[PIERWSZY]);
    return 0;
}
