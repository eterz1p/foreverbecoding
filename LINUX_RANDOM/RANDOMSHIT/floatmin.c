#include <stdio.h>
#include <float.h>

int main() {
    printf("Smallest negative float: %e\n", -FLT_MAX);
    printf("Largest positive float: %e\n", FLT_MAX);
    return 0;
}
