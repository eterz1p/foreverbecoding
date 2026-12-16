#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <assert.h>
#include <time.h>

    
void Spin(unsigned int duration)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    long long ms_start = (long long)tv.tv_sec * 1000000 + tv.tv_usec;
    long long ms_curr  = ms_start;
    do { 
        gettimeofday(&tv, NULL);
        ms_curr = (long long)tv.tv_sec * 1000000 + tv.tv_usec;
    } while (ms_curr - ms_start <= 1000000);

}

int
main(int argc, char* argv[])
{
    if (argc != 2) {
        fprintf(stderr, "USAGE: CPU <string>\n");
        exit(1);
    }

    Spin(1);
}
