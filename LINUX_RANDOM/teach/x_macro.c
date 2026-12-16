/* x_macro.c */
#include <stdio.h>

#define ITEMS_LIST \
    X(SWORD) \
    X(SHIELD) \
    X(TORCH) \
    X(CAT) \
    X(BAT) 

typedef enum {
#define X(arg) arg,
ITEMS_LIST
#undef X
} Items;

const char* items_list[] = {
#define X(arg) #arg,
ITEMS_LIST
#undef X
};

int main(void)
{
    size_t count = sizeof(items_list)/sizeof(char*);
    
    for (int i = 0; i < count; i++) {
        printf("%s\n", items_list[i]);
    }

    return 0;
}
