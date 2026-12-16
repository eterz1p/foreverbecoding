#ifndef DHT_H_
#define DHT_H_

#include <stddef.h>
#include <stdint.h>

#ifndef DHT_INIT_CAP
#define DHT_INIT_CAP 256
#endif
//:let g:neovide_scale_factor += 0.1
// ctrl + v shift+i "type" esc (multi fucking line typing XD)

typedef struct {
    char* key;
    uint64_t data;
} HashEntry;

typedef struct {
    HashEntry* items;
    size_t count;
    size_t capacity;
} DynamicHashTable;

void dht_insert_data(DynamicHashTable* dht, const char* key, uint64_t data);
uint64_t dht_retrive_data(const DynamicHashTable* dht, const char* key);
void dht_grow(DynamicHashTable* dht);
void dht_free_structure(DynamicHashTable* dht);



#endif
