#ifndef RANEN_RANDOM_H
#define RANEN_RANDOM_H

#include <stdint.h>

uint64_t ranen_range(uint64_t min, uint64_t max);
double   ranen_double(void);
float    ranen_float(void);
int      ranen_coin_flip(void);  


#endif
