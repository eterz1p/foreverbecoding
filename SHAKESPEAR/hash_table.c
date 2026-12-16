#include "hash_table.h"

#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

// copy whole buffer :%y

void dht_grow(DynamicHashTable* dht);

static uint64_t fnv_1a_hash(const char* input)
{
    const uint64_t prime = 1099511628211ULL;
    uint64_t hash = 14695981039346656037ULL; 

    while (*input) {
        hash ^= (uint8_t)*input;
        hash *= prime;
        input++;
    }

    return hash;                  
}

uint64_t dht_retrive_data(const DynamicHashTable* dht, const char* key)
{
    assert(dht != NULL && "DHT can't be NULL!");

    if (key == NULL) return UINT64_MAX; // let UINT64_MAX be sentinel.
                                        
    uint64_t index = fnv_1a_hash(key) & (dht->capacity - 1); 
    
    if (dht->items[index].key == NULL) {
        return UINT64_MAX;
    }
    
    if (strcmp(dht->items[index].key, key) == 0) {
        return dht->items[index].data;
    }
    
    uint64_t initial_index = index;
    while (dht->items[index].key != NULL) {

        if (strcmp(dht->items[index].key, key) == 0) {
            return dht->items[index].data;
        }

        index = (index+1) % dht->capacity;
        
        if (index == initial_index) {

            break;
        }

    }
    return UINT64_MAX;
}

void dht_grow(DynamicHashTable* dht)
{
    if (dht->capacity == 0) {
       // dht->items = malloc(sizeof(*dht->items)*DHT_INIT_CAP);
        dht->items = calloc(DHT_INIT_CAP, sizeof(*dht->items));
        assert(dht->items != NULL && "Initial malloc failed!");
        dht->capacity = DHT_INIT_CAP;
    }
    else
    {
        // if (dht->capacity > dht->capacity * 2 ) // my approach lols
        if (dht->capacity > SIZE_MAX / 2) {
            assert(0 && "SIZE_T OVERFLOW!");
        }
        size_t new_cap = dht->capacity * 2;  
        HashEntry* tmp = realloc(dht->items, sizeof(*dht->items)*new_cap); // SIZE OF BYTES NOT ELEMENTSSSSSSSSSSS
        assert(tmp != NULL && "Realloc failed!");
        memset(tmp + dht->capacity, 0, dht->capacity * sizeof(*tmp)); // zero out.
        dht->items = tmp;
    
        // REHASH                           // old cap
        for (int old_index = 0; old_index < dht->capacity; old_index++) {

            if (dht->items[old_index].key != NULL) {
                                
                uint64_t new_index = fnv_1a_hash(dht->items[old_index].key) & (new_cap - 1); 

                if (dht->items[new_index].key == NULL) {

                    dht->items[new_index].key = dht->items[old_index].key; 
                    dht->items[new_index].data = dht->items[old_index].data;
                    dht->items[old_index].key = NULL;
                    dht->items[old_index].data = 0;

                }
                else
                {
                    while (dht->items[new_index].key != NULL) {
                        new_index = (new_index+1) % new_cap; 
                    }
                    assert(dht->items[new_index].key == NULL); // safety net

                    dht->items[new_index].key = dht->items[old_index].key; 
                    dht->items[new_index].data = dht->items[old_index].data;
                    dht->items[old_index].key = NULL;
                    dht->items[old_index].data = 0;

                }
                
            }

        }

        dht->capacity = new_cap;
        
    }
}

void dht_insert_data(DynamicHashTable* dht, const char* key, uint64_t data)
{
    assert(dht != NULL && "DHT can't be NULL!");
    assert(key != NULL && "KEY can't be NULL!");
    
    if (dht->count + 1 > dht->capacity) {
        dht_grow(dht);        
    }

    uint64_t index = fnv_1a_hash(key) & (dht->capacity - 1); // & only works if capacity powers of 2
    
    if (dht->items[index].key == NULL) { // if empty slot :D
    
        // add entry
        dht->items[index].key = strdup(key); 
        assert(dht->items[index].key != NULL && "strdup FAILED!");
        dht->items[index].data = data;

        dht->count++;
    }
    else
    {   //index = (index+1) % 10;
        while (dht->items[index].key != NULL) {
            
            if (strcmp(dht->items[index].key, key) == 0) {
                dht->items[index].data = data; 
                return;
            }

            index = (index+1) % dht->capacity; 
        }
        assert(dht->items[index].key == NULL);
        
        //add entry
        dht->items[index].key = strdup(key); 
        assert(dht->items[index].key != NULL && "Strdup FAILED!");
        dht->items[index].data = data;       

        dht->count++;
    }
}

void dht_free_structure(DynamicHashTable* dht)
{
    assert(dht != NULL && "DHT can't be NULL!");

    for (int i = 0; i < dht->capacity; i++) {
        free(dht->items[i].key);
        dht->items[i].data = 0;
    }
    free(dht->items);
    dht->count = 0;
    dht->capacity = 0;
}
