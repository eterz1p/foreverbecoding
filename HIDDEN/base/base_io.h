#ifndef BASE_IO_H_
#define BASE_IO_H_

#include <stdio.h>
#include <stdlib.h>

#define PERMA_ASSERT(x) do { \
    if (!(x)) { \
        fprintf(stderr, "Perma assert triggered! FILE:%s  LINE:%d", __FILE__, __LINE__); \
        abort(); \
    } \
 } while (0)

#define UNREACHABLE() do { \
    fprintf(stderr, "Unreachable triggered! FILE:%s LINE:%d", __FILE__, __LINE__); \
    abort(); \
} while (0)

#endif /* BASE_IO_H_ */