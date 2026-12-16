#ifndef BASE_RAW_H_
#define BASE_RAW_H_

#define internal        static
#define global_variable static
#define local_persist   static

#define UNUSED(var) ((void)(var))
#define ARRLEN(arr) (sizeof((arr))/sizeof(*(arr)))
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) MIN(MAX(x, lo), hi)
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define ABS_F32(x) ((x) < 0.0f ? -(x) : (x))
#define SQUARE(x) ((x)*(x))

#define U8_PTR(ptr) ((uint8_t *)(ptr))

//size_t offset = (size_t)&((Input*)0)->keyboard_buttons_held;
//#define OFFSET_MIGOS(struct_name, struct_member) ((uint64_t)&((struct_name*)0)->struct_member)

#define STR2(x) #x
#define STR(x) STR2(x)
// STR pattern explained... //
// #define LOCATION "File: " __FILE__ ", Line: " STR(__LINE__)
// expands to something like:
// "File: main.c, Line: 42"
// Without the two-macro pattern, STR2(__LINE__)
// would give you the useless string "__LINE__"
// instead of the actual line number.

#define KiB(x) ((x)*1024)
#define MiB(x) ((x)*1024*1024)
#define GiB(x) ((x)*1024*1024*1024)

#endif /* BASE_RAW_H_ */