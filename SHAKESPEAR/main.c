#include "word_counter.h"

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

//////////////////////////
// FILE HANDLING
//////////////////////////
typedef struct {
    FILE* f;
    size_t size;
    const char* file_name;
} FileHandle;

FileHandle* file_open(const char* file_name, const char* modes)
{
    FileHandle* file = malloc(sizeof(*file));
    if (file == NULL) {
        return NULL;
    }

    file->f = fopen(file_name, modes);
    if (file->f == NULL) {
        free(file);
        return NULL;
    }

    fseek(file->f, 0L, SEEK_END);
    file->size = ftell(file->f);
    rewind(file->f);

    file->file_name = file_name;

    return file;
}

void file_close(FileHandle* file)
{
    if (file != NULL) {
        if (file->f) {
            fclose(file->f);
        }
        free(file);
    }
}

void* file_load_contents(FileHandle* file)
{
    void* contents = malloc(file->size + 1);
    if (contents == NULL) {
        return NULL;
    }

    if (fread(contents, 1, file->size, file->f) == 0) {
        free(contents);
        return NULL;
    }
    ((char*)contents)[file->size] = '\0';

    return contents;
}
//////////////////////////
//////////////////////////

typedef struct {
    char** strings;
    size_t* freq;
    size_t count;
    size_t capacity;
} WordFreqCounter;


#define WFQ_INITIAL_SIZE 256

void wfq_free(WordFreqCounter* wfq) {
    for (int i = 0; i < wfq->count; i++) {
        free(wfq->strings[i]);
    }
    free(wfq->strings);
    free(wfq->freq);
}

void wfq_print_stats(WordFreqCounter* wfq)
{
    printf("[COUNT: %zu]", wfq->count);
    printf("[CAPACITY: %zu]", wfq->capacity);

    // for (int i = 0; i < wfq->count; i++) {
    //     printf("[WORD: %s | %zu occured times]\n", wfq->strings[i], wfq->freq[i]);
    // }
    
    // find max
    size_t max = 0;
    int max_idx = 0;
    for (int i = 0; i < wfq->count; i++) {
        if (max < wfq->freq[i]) {
            max = wfq->freq[i];
            max_idx = i;
        }
    }

    printf("[HIGHEST WORD COUNT => %s, %zu]\n", wfq->strings[max_idx], wfq->freq[max_idx]);
}


bool wfq_is_string(WordFreqCounter* wfq, const char* string, size_t* index)
{
    bool result = false;
    // la linear 
    for (int i = 0; i < wfq->count; i++) {
        if (strcmp(wfq->strings[i], string) == 0) {
            *index = i;
            return true;
        }
    }
    *index = 69;
    return false;
}

int wfq_add_string(WordFreqCounter* wfq, char* string)
{
    if (wfq == NULL || string == NULL) {
        return 1;
    } 
     
    size_t optional_idx;
    if (wfq_is_string(wfq, string, &optional_idx)) {
        wfq->freq[optional_idx]++;
        return 0;
    }
    else // completly new token.
    {
        if (wfq->capacity < wfq->count + 1) {
            if (wfq->count == 0) {
                wfq->strings = calloc(WFQ_INITIAL_SIZE, sizeof(char*));
                wfq->freq = calloc(WFQ_INITIAL_SIZE, sizeof(size_t));
                wfq->capacity = WFQ_INITIAL_SIZE;
            }
            else
            {
                size_t new_cap = wfq->capacity * 2; 
                wfq->strings = realloc(wfq->strings, new_cap * sizeof(char*));
                wfq->freq = realloc(wfq->freq, new_cap * sizeof(size_t));
                memset(wfq->strings+wfq->capacity, 0, sizeof(char*)*(new_cap - wfq->capacity));
                memset(wfq->freq+wfq->capacity, 0, sizeof(size_t)*(new_cap - wfq->capacity));
                wfq->capacity = new_cap;
            }
        }
        
        wfq->strings[wfq->count] = string;
        wfq->freq[wfq->count]++;
        wfq->count++;

    }
    return 0;    
}
#define WORD_BUFFER_SIZE 256

#if 0
int main(void)
{
    WordFreqCounter wfq = {0}; //linear
    FileHandle* fh = NULL;

    const char* file_name = "text.txt";
    fh = file_open(file_name, "r");
    if (fh != NULL) {
    
        char* file_data = (char*)file_load_contents(fh);

        
        char buffer[WORD_BUFFER_SIZE];
        size_t index = 0; 
        size_t word_index = 0;

        while (file_data[index] != '\0') 
        {

            if (file_data[index] == ' ' || file_data[index] == '\n') {

                if (word_index > 0) {
                    buffer[word_index] = '\0';
                    char* word = strdup(buffer);
                    wfq_add_string(&wfq, word);
                    word_index = 0;
                }

                index++;

            }
            else
            {
                if (word_index < WORD_BUFFER_SIZE - 1) {
                    buffer[word_index++] = file_data[index];
                }
                index++;
            }
            

        }
        
        if (word_index > 0) {
            buffer[word_index] = '\0';
            char* word = strdup(buffer);
            wfq_add_string(&wfq, word);
        }
    
        wfq_print_stats(&wfq);
        
        wfq_free(&wfq);
        free(file_data);
        file_close(fh);
        return 0;
    }
    else
    {
        printf("File %s failed to open!", file_name);
        return 1;
    }
}
#endif

#define log_error(...) do { fprintf(stderr, __VA_ARGS__); } while (0)

int main(void)
{
    HashWordFreqCounter fchw = {0};
    int fchw_initialized = 0;
    int result = 1; // assume failure
                    
    const char* file_name = "shakespear.txt";
    FileHandle* fh = NULL;
    char* file_data = NULL;
   
    fh = file_open(file_name, "r");
    if (fh == NULL) {
        log_error("Failed to open file: %s\n", file_name);
        goto cleanup;
    }
    
    file_data = (char*)file_load_contents(fh);
    if (file_data == NULL) {
        log_error("Failed to read file contents! %s", file_name);
        goto cleanup;
    }
    
    if (fchw_init(&fchw)) {
        log_error("Word counter initialization failed!\n");
        goto cleanup;
    }
    fchw_initialized = 1;
    
    if (fchw_process(&fchw, file_data)) {
        log_error("Process failed! Exiting...\n");
        goto cleanup;
    }
    
    fchw_show_results(&fchw);
    result = 0; // success
    
cleanup:
    if (fchw_initialized) fchw_destroy(&fchw);
    free(file_data);
    if (fh) file_close(fh);
    return result;
}
