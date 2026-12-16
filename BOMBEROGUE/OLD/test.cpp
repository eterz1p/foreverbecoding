#include <stdio.h>
#include "../elog.h"

typedef struct {
    int id;
} Item;

// 1U   unsigned int
// 1L   long
// 1UL  unsigned long
// 1LL  long long  (signed 64-bit)
// 1ULL unsigned long long (unsigned 64-bit)  ← most common for bitmasks

#define MAX_ITEMS (1ULL<<10)
// [x][x][x][x][x][][][][][][][][][][]
Item items[MAX_ITEMS];
unsigned int item_count;

bool add_item(int id)
{
    if (item_count >= MAX_ITEMS)
    {
        return false;
    }
    items[item_count++] = Item{id};
    return true;
}

bool item_test(int id)
{
    if (id == 1 || id == 2 || id == 5 || id == 6) {
        return true;
    }
    return false;
}

int main(void)
{
    elog_u(item_count);
    for (int i = 0; i < 4; i++) {
        bool ret = add_item(i);
        if (!ret) {
            elog_abort("FULL");
        }
    }
    elog_u(item_count);
    elog("first loo:");
    elog_d(item_count);
    for (int i = 0; i < item_count; i++)
    {
        elog_d(items[i].id);
    }


    for (int i = 0; i < item_count;)
    {
        if (item_test(items[i].id))
        {
            item_count--;
            items[i].id = items[item_count].id;
        }
        else
        {
            i++;
        }
    }

    elog("SECOND LOOP:");
    elog_d(item_count);
    for (int i = 0; i < item_count; i++)
    {
        elog_d(items[i].id);
    }



}