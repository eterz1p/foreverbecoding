#ifndef BASE_RAW_H_
#define BASE_RAW_H_

#define global        static
#define internal      static
#define local_persist static

#define unused(var) ((void)(var))
#define ETER_ARRLEN(arr) (sizeof((arr))/sizeof(*(arr)))
#define ETER_MIN(a,b) ((a) < (b) ? (a) : (b))
#define ETER_MAX(a,b) ((a) > (b) ? (a) : (b))
#define ETER_ABS(x) ((x) < 0 ? -(x) : (x))

#define KiB(x) ((x)*1024)
#define MiB(x) ((x)*1024*1024)
#define GiB(x) ((x)*1024*1024*1024)

#endif /* BASE_RAW_H_ */