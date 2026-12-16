#include <stdint.h>
#include <time.h>
#include <stdbool.h>
#include <stddef.h>
#include "elog.h"

// base types
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

// THIS IS BAD, STUDY IT!
// // Thrashing-prone: accessing a large matrix with poor stride
// for (int i = 0; i < N; i++)
//     for (int j = 0; j < N; j++)
//         result += matrix[j][i];  // column-major on a row-major array

#define unused(var) ((void)(var))

struct sll_list {
    struct sll_list* next;
};
typedef struct sll_list singly_linked_list;

bool sll_list_empty(struct sll_list root)
{
    return !root.next;
}

void sll_free(struct sll_list* root)
{
    root->next = NULL;
}

void sll_append(struct sll_list* root, struct sll_list* appendix)
{
    struct sll_list* walker = root;
    while (walker->next != NULL) {
        walker = walker->next;
    }
    walker->next = appendix;
    walker->next->next = NULL;
}

struct dll_list {
    struct dll_list* next;
    struct dll_list* prev;
};
typedef struct dll_list doubly_linked_list;

typedef struct {
    i32 x;
    i32 y;
} i32_vec2;

typedef struct ChunkData {
    //u8       blocks[16][16];
    i32_vec2 coords;
    u64      test_data;
    // need to test out patterns
    //struct ChunkData* next_chunks_that_need_save;
    struct sll_list save_list;
} ChunkData;


#define CHUNKS_IN_BUFFER_COUNT (64)
ChunkData g_chunks[CHUNKS_IN_BUFFER_COUNT];
struct sll_list g_chunks_that_need_save;

void init_chunks(void)
{
    for (int i = 0; i < CHUNKS_IN_BUFFER_COUNT; i++) {
        g_chunks[i].test_data = i;
    }
}

// void chunks_do_some_work(ChunkData* chunks)
// {
//     for (int i = 0; i < CHUNKS_IN_BUFFER_COUNT; i++) {
//         u32 x = rand() % 2; 
//         if (x == 1) { }
//     }
// }


int main(int argc, char* argv[])
{   
    unused(argc);
    unused(argv);
    srand(time(NULL));

    sll_append(&g_chunks_that_need_save, &g_chunks[1].save_list);
    sll_append(&g_chunks_that_need_save, &g_chunks[2].save_list);
    sll_append(&g_chunks_that_need_save, &g_chunks[3].save_list);
    sll_append(&g_chunks_that_need_save, &g_chunks[4].save_list);
    sll_append(&g_chunks_that_need_save, &g_chunks[5].save_list);
    sll_append(&g_chunks_that_need_save, &g_chunks[6].save_list);

    sll_free(&g_chunks_that_need_save);

    // elog_zu(offsetof(ChunkData, save_list));
    // elog_p(((char*)&g_chunks[1].save_list)-offsetof(ChunkData, save_list));
    // elog_p(&g_chunks[1]);

    struct sll_list* walker = &g_chunks_that_need_save;
    while (walker->next != NULL) {
        elog_s("LOOP");
        ChunkData* data = (ChunkData*)(((char*)walker->next)-offsetof(ChunkData, save_list));
        elog_zu(data->test_data);
        walker = walker->next;
    }

    elog_s("BYE");

    return 0;
}
