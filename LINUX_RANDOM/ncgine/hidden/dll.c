// #include <dlfcn.h>
//
// void* dlopen(const char* path, int flags);
// void* dlsym(void* handle, const char* symbol);
// int dlclose(void* handle);
// const char* dlerror(void);
#include <stdio.h>
#include "dielelka.h"
int main(void)
{
    printf("%d\n", dll_add(5, 5));
    return 0;
}


