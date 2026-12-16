#include "word_counter.h"
#include "hash_table.h"

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
// :let g:neovide_scale_factor += 0.1

int fchw_init(HashWordFreqCounter* fchw)
{ //placeholder mostly
    if (fchw == NULL) return 1;
    memset(fchw, 0, sizeof(*fchw));
    return 0;
}

void fchw_show_results(HashWordFreqCounter* fchw)
{   size_t max = 0;
    char* corresponding_word = NULL;
    for (int i = 0; i < fchw->dht.capacity; i++) {
        if (max < fchw->dht.items[i].data) {
            max = fchw->dht.items[i].data;
            corresponding_word = fchw->dht.items[i].key;
        }
    }     
    printf("[RESULT! WORD: %s OCCURED %zu TIMES!]\n", corresponding_word, max); 
    printf("[DHT STATS: COUNT: %zu | CAP: %zu]\n", fchw->dht.count, fchw->dht.capacity);
}

void fchw_destroy(HashWordFreqCounter* fchw)
{
    if (fchw != NULL) {
        dht_free_structure(&fchw->dht);
    } 
}

int fchw_process(HashWordFreqCounter* fchw, const char* filedata)
{
    char word[FCHW_MAX_WORD_SIZE];
    size_t index = 0; 
    size_t word_index = 0;

    while (filedata[index] != '\0')
    {
        if (filedata[index] == ' ' || filedata[index] == '\n') {

            if (word_index > 0) {
                word[word_index] = '\0';
                if (fchw->dht.count == 0) {
                    dht_grow(&fchw->dht);
                }
                uint64_t data = dht_retrive_data(&fchw->dht, word); 
                if (data == UINT64_MAX) {
                    // first occurance.
                    data = 1;
                }
                else
                {
                    data++;
                }

                dht_insert_data(&fchw->dht, word, data);
                word_index = 0;
            }

            index++;

        }
        else
        {
            if (word_index < FCHW_MAX_WORD_SIZE - 1) {
                word[word_index++] = filedata[index];
            }
            index++;
        }
    }

    if (word_index > 0) {
        word[word_index] = '\0';
        uint64_t data = dht_retrive_data(&fchw->dht, word); 
        if (data == UINT64_MAX) {
            // first occurance.
            data = 1;
        }
        else
        {
            data++;
        }

        dht_insert_data(&fchw->dht, word, data);
    }
    
    return 0;
}


