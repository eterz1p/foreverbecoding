#ifndef BASE_RAW_H_
#define BASE_RAW_H_

#define global        static
#define internal      static
#define local_persist static

#define UNUSED(var) ((void)(var))
#define ARRLEN(arr) (sizeof((arr))/sizeof(*(arr)))
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) MIN(MAX(x, lo), hi)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define SQUARE(x) ((x)*(x))

#define KiB(x) ((x)*1024)
#define MiB(x) ((x)*1024*1024)
#define GiB(x) ((x)*1024*1024*1024)

#endif /* BASE_RAW_H_ */