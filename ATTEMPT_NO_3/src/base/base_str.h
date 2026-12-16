#ifndef BASE_STR_H_
#define BASE_STR_H_

#include "base_types.h"

// NOTE(eter): Debug print needs this for now.
#include <stdio.h>

typedef struct {
    uint8_t* mem;
    uint32_t size;
} base_str8;

typedef struct {
    uint8_t* mem;
    uint32_t size;
    uint32_t capacity;
} base_str8_mutable; 

#define BASE_STR_API static inline

// TODO(eter): This b_str8_lit needs to be checked.
#define b_str8_lit(str_lit) (base_str8){(str_lit), sizeof((str_lit))};

BASE_STR_API void b_str8_debug_print(base_str8 str)
{
    printf("[str8.mem: %.*s | str8.size: %u]\n", (int)str.size, (char*)str.mem, str.size);
} 

// b_str8_chop_off_including(&temp_path_str, '\\');

BASE_STR_API base_str8 b_str8_join(base_str8 str1, base_str8 str2, ScratchBuffer* arena)
{
    assert(arena);
    uint8_t* memory = scratch_buffer_bump(arena, str1.size+str2.size);
    assert(memory);
    memcpy(memory, str1.mem, str1.size);
    memcpy(memory + str1.size, str2.mem, str2.size);   
    base_str8 s;
    s.mem = memory;
    s.size = str1.size+str2.size;
    return s; 
}

BASE_STR_API base_str8 b_str8_join_with_cstr(base_str8 str, const char* cstr, ScratchBuffer* arena)
{
    assert(cstr);
    assert(arena);
    uint8_t* memory = NULL;
    base_str8 new_str = {0};
    size_t cstr_len = strlen(cstr);
    if (cstr_len == 0)
    {
        memory = scratch_buffer_bump(arena, str.size);
        assert(memory);

    }
    
}

BASE_STR_API base_str8 b_str8_chop_off_including(base_str8 str, char delimiter, ScratchBuffer* arena)
{
    assert(arena);
    base_str8 new_str = {0};
    for (int i = str.size - 1; i >= 0; i--)
    {
        char curr_c = *(str.mem + i);
        if (curr_c == delimiter)
        {
            uint8_t* memory = scratch_buffer_bump(arena, i);
            assert(memory);
            memcpy(memory, str.mem, i);
            new_str.mem = memory;
            new_str.size = i;
            return new_str;
        }
    }
    return new_str;
}

BASE_STR_API void b_str8_chop_off_including_in_place(base_str8* str, char delimiter)
{
    assert(str);
    for (int i = str->size - 1; i >= 0; i--)
    {
        char curr_c = *(str->mem + i);
        if (curr_c == delimiter)
        {
            str->size = i;
            return;
        }
    }
}

#endif /* BASE_STR_H_ */