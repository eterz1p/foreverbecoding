#include <stdint.h>
#include <assert.h>
#include "base_raw.h"
#include "base_dep.h"
#include "elog.h"

// my guiding light.
// https://www.gingerbill.org/article/2019/02/08/memory-allocation-strategies-002/
internal inline bool is_power_of_two(uintptr_t x) 
{
	return (x & (x-1)) == 0;
}

typedef struct {
    u8* memory;
    u64 capacity; // in bytes
    u64 current_offset;
} LinearArena;

#ifndef DEFAULT_ALIGNMENT
#define DEFAULT_ALIGNMENT (2*sizeof(void *))
#endif

LinearArena linear_arena_init(void* memory, u64 size)
{
    assert(memory);
    LinearArena arena;
    arena.memory = (u8*)memory;
    arena.capacity = size;
    arena.current_offset = 0;
    return arena;
}

void run_me(void)
{
    uintptr_t align_to = DEFAULT_ALIGNMENT;
    assert(is_power_of_two(align_to));

    int* xptr = (int*)malloc(1024);
    int* p = xptr;

    elog_p(p);
    elog_llu((uintptr_t)p); 

    uintptr_t modulo = (uintptr_t)p & (align_to-1);
    
    if (modulo != 0) {
        elog("Not aligned");
		p += align_to - modulo;
    }
    else
    {
        elog("aligned");
    }





}