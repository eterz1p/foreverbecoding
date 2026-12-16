#ifndef WORD_FREQ_H_
#define WORD_FREQ_H_

#include "hash_table.h"

#ifndef FCHW_MAX_WORD_SIZE
#define FCHW_MAX_WORD_SIZE 256
#endif

typedef struct {
    DynamicHashTable dht;
} HashWordFreqCounter;

int  fchw_init(HashWordFreqCounter* fchw);
void fchw_destroy(HashWordFreqCounter* fchw);
int  fchw_process(HashWordFreqCounter* fchw, const char* filedata);
void fchw_show_results(HashWordFreqCounter* fchw);

// print stats.


#endif /*WORD_FREQ_H_*/
