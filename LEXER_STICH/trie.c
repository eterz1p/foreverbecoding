/* trie.c */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef uint32_t bool_u32;

#define NUM_CHARS (256)

typedef struct trienode {
    struct trienode* children[NUM_CHARS];
    bool_u32 terminal; 
} trienode;

trienode* createnode()
{
    trienode* newnode = malloc(sizeof(*newnode));
    for (int i = 0; i < NUM_CHARS; i++)
    {
        newnode->children[i] = NULL;
    }
    newnode->terminal = (0);
    return newnode;
}

bool_u32 trieinsert(trienode** root, const char* text)
{


}

int main(void)
{
    return 0;
}
