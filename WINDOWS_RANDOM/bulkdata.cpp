#include "../elog.h"
#include "../base_dir/base_all.h"
#include <assert.h>

// https://ruby0x1.github.io/machinery_blog_archive/post/data-structures-part-1-bulk-data/index.html
// RUN THIS IN A DEBUGGER !!!
// CONTINUE READING THE BLOG !!!

typedef int64_t free_list;

#define UINT32_MY_MAX (0xFFFFFFFF)
#define INVALID_ID (UINT32_MY_MAX)

struct Object
{
    uint16_t dmg;
    uint16_t health;
    /**
     * ...
     * ...
     * ...
     */
    free_list next;
};

#define MAX_OBJECTS (1024)
struct ObjectInBulk
{
    Object items[MAX_OBJECTS]; 
    free_list head;
    uint32_t count;
};


uint32_t object_add(ObjectInBulk* bd, Object* object)
{
    assert(bd);
    assert(object);
    if (bd->count < MAX_OBJECTS)
    {
        if (bd->head != -1)
        {
            free_list slot = bd->head;
            bd->head = bd->items[slot].next;
            bd->items[slot] = *object;
            return slot;
        }
        else
        {
            uint32_t id_to_be_returned = bd->count;
            bd->items[bd->count++] = *object;
            return id_to_be_returned;
        }
    }
    return INVALID_ID; 
}


void object_delete(ObjectInBulk* bd, uint32_t i)
{
    assert(bd);
    free_list slot = bd->head;
    bd->head = i;
    bd->items[i].next = slot;
}

Object create_object(uint16_t dmg, uint16_t health)
{
    Object obj = {0};
    obj.dmg = dmg;
    obj.health = health;
    return obj;
}

global ObjectInBulk objects; 

int main(void)
{
    elog("Hello, world!");
    // init = head needs to be -1 wich means empty "zero is initalization" does not work unfortunately here :(
    objects.head = -1;

    Object obj = create_object(10, 100);
    object_add(&objects, &obj);


    return 0;
}