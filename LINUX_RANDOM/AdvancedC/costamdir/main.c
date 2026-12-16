#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

// #define MAX_PATH_LEN 512

// static char*
// str_duplicate(const char *src)
// {
//     char *ret;
//     size_t len = strlen(src);
//     if (!len) return 0;
//     ret = (char*)malloc(len+1);
//     if (!ret) return 0;
//     memcpy(ret, src, len);
//     ret[len] = '\0';
//     return ret;
// }

// static char**
// dir_list(const char *dir, int return_subdirs, size_t *count)
// {
//     size_t n = 0;
//     char buffer[MAX_PATH_LEN];
//     char **results = NULL;
//     const DIR *none = NULL;
//     size_t capacity = 32;
//     size_t size;
//     DIR *z;

//     assert(dir); // assert that that's trueee
//     assert(count);

//     strncpy(buffer, dir, MAX_PATH_LEN);
//     buffer[MAX_PATH_LEN - 1] = 0;
//     n = strlen(buffer);

//     if (n > 0 && (buffer[n-1] != '/'))
//         buffer[n++] = '/';

//     size = 0;

//     z = opendir(dir);
//     if (z != none) {
//         int nonempty = 1;
//         struct dirent *data = readdir(z);
//         nonempty = (data != NULL);
//         if (!nonempty) return NULL;

//         do {
//             DIR *y;
//             char *p;
//             int is_subdir;
//             if (data->d_name[0] == '.')
//                 continue;

//             strncpy(buffer + n, data->d_name, MAX_PATH_LEN-n);
//             y = opendir(buffer);
//             is_subdir = (y != NULL);
//             if (y != NULL) closedir(y);

//             if ((return_subdirs && is_subdir) || (!is_subdir && !return_subdirs)){
//                 if (!size) {
//                     results = (char**)calloc(sizeof(char*), capacity);
//                 } else if (size >= capacity) {
//                     void *old = results;
//                     capacity = capacity * 2;
//                     results = (char**)realloc(results, capacity * sizeof(char*));
//                     assert(results);
//                     if (!results) free(old);
//                 }
//                 p = str_duplicate(data->d_name);
//                 results[size++] = p;
//             }
//         } while ((data = readdir(z)) != NULL);
//     }

//     if (z) closedir(z);
//     *count = size;
//     return results;
// }

#define MOJ_MAX 512

int
main(void)
{
    char* source = ".";
    char target[MOJ_MAX]; 
    strncpy(target, source, MOJ_MAX); // copies and fillls every byte '\0'
                                      // but if string is larger than MOJ_MAX 
                                      // it does not null termiantes it


    target[MOJ_MAX - 1] = '\0'; // hence this
    //size_t n = strlen(target); // no null termiantor

    
    DIR* dir = opendir(source);
    if (dir == NULL) {
        printf("failed to opendir!\n");
        return 1;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {

        if (strcmp(entry->d_name, ".") == 0 || 
            strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        struct stat s;
        stat(entry->d_name, &s);


        if (S_ISDIR(s.st_mode)) {
            printf("[FOLDER]: %s ", entry->d_name);
        }
        else {
            printf("[FILE]: %s ", entry->d_name);
            mkdir("folder2", 0);
        }

        putchar('\n');
        
    }
        


    return 0;
}
