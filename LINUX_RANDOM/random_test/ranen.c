#include "ranen.h"

#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <time.h>
#include <assert.h>
#include <stdbool.h>

#include "splitmix64.h"
#include "xoshiro256starstar.h"

// including min, max.
uint64_t ranen_range(uint64_t min, uint64_t max)
{
    return xoshiro256_next() % (max + 1 - min) + min;
}

double ranen_double(void)
{
    return (xoshiro256_next() >> 11) * 0x1.0p-53;
}

float ranen_float(void)
{
    return (xoshiro256_next() >> 40) * 0x1.0p-24f;
}

int ranen_coin_flip(void)
{
    return ranen_range(0, 1);
}

bool ranen_chance(double probability)
{
    assert(probability >= 0.0 && probability <= 1.0f);
    return ranen_double() < probability;
}

int ranen_dice(int sides) 
{
    return ranen_range(1, sides);
}



