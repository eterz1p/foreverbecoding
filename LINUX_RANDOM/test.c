int main(void) 
{
    int a[5] = {10, 20, 30, 40, 50};
    int *p = a; // decay: a becomes &a[0]
    return 0;
}

typedef struct {
    char   c;   // 1 byte
    float d;   // 4 bytes
} SomeStruct;

int main(void) 
{
    // 1 + 4 = 5 bytes.
    printf("sizeof(SomeStruct) = %zu\n", sizeof(SomeStruct)); 
    // But output == 8 bytes. *typically
    return 0;
}

#include <stdio.h>
#include <stddef.h>   // offsetof

typedef struct {
    char  c;   // 1 byte + 3 padding
    float d;   // 4 bytes
} SomeStruct;

int main(void)
{
    printf("sizeof(SomeStruct) = %zu\n", sizeof(SomeStruct));   // typically 8
    printf("offsetof(c) = %zu\n", offsetof(SomeStruct, c));     // 0
    printf("offsetof(d) = %zu\n", offsetof(SomeStruct, d));     // 4
    return 0;
}

#define OffsetOf(type, Member) ((size_t)&(((type *)0)->Member))

typedef struct {
    char   c;
    float  f;
    double d;
} Union;

typedef struct {
    int tag;
    union {
        char   c;
        float  f;
        double d;
    } u;
} TaggedUnion;

// BUT BEWARE OF STRICT ALIASING!
float    f = 1.0f;
uint32_t u = *(uint32_t *)&f;


int a[5] = {10, 20, 30, 40, 50};
printf("%d\n", *(a + 2));

typedef struct {
    int x;
} FocalPoint;

typedef struct {
    int y;
} PointInTime; 



FocalPoint* focal_point_get_current(PointInTime point_in_time);

int main(int argc, char** argv)
{
    // Your code here...
    return 0;
}


int n = 7;
printf("%d\n", n);
// vs
elog_d(n);







