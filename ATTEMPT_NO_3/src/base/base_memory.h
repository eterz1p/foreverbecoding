#ifndef BASE_MEMORY_H_
#define BASE_MEMORY_H_

#include "base_raw.h"
#include "base_types.h"

#include <string.h>
#define MEMZERO(s) memset(&(s), 0, sizeof(s))
#define MEMZERO_PTR(p) memset((p), 0, sizeof(*p))

#include <assert.h>

// Thin logic wrapper around provided memory.
struct ScratchBuffer
{
    uint8_t* memory;
    uint64_t cursor;
    uint64_t cursor_saved;
    uint64_t capacity;
};

static uint8_t* scratch_buffer_init(ScratchBuffer* scratch, uint64_t capacity, void* memory_source)
{
    if (scratch == NULL || memory_source == NULL)
    {
        return NULL;
    }

    scratch->memory = (uint8_t*)memory_source;
    scratch->cursor = 0;
    scratch->capacity = capacity;

    return scratch->memory;
}

static uint8_t* scratch_buffer_bump(ScratchBuffer* scratch, uint64_t size)
{
    if (scratch == NULL)
    {
        return NULL;
    }
    if (scratch->cursor + size > scratch->capacity)
    {
        return NULL;
    }

    // MACRO CANDIDATE.
    uint8_t* base = (uint8_t*)scratch->memory;
    uint8_t* ptr = base + scratch->cursor;

    scratch->cursor += size;   

    return (uint8_t*)ptr;
}

static uint8_t* scratch_buffer_bump_zeroed(ScratchBuffer* scratch, uint64_t size)
{
    if (scratch == NULL)
    {
        return NULL;
    }
    if (scratch->cursor + size > scratch->capacity)
    {
        return NULL;
    }

    // MACRO CANDIDATE.
    uint8_t* base = (uint8_t*)scratch->memory;
    uint8_t* ptr = base + scratch->cursor;

    memset(ptr, 0, size);

    scratch->cursor += size;   

    return (uint8_t*)ptr;
}

static inline void scratch_buffer_reset(ScratchBuffer* scratch)
{
    assert(scratch); // just to catch bugs...
    if (scratch)
    {
        scratch->cursor = 0;
    }
}

static inline void scratch_buffer_save_cursor(ScratchBuffer* scratch)
{
    assert(scratch);
    scratch->cursor_saved = scratch->cursor;
}

static inline void scratch_buffer_restore_cursor(ScratchBuffer* scratch)
{
    assert(scratch);
    scratch->cursor = scratch->cursor_saved;    
}

#endif /* BASE_MEMORY_H_ */
