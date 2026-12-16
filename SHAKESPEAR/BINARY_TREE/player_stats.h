#ifndef PLAYER_STATS_H_
#define PLAYER_STATS_H_

#include <cstdint>
#include <stdint.h>

typedef struct {
    uint64_t max_lvl;
    uint64_t monsters_killed;
    uint64_t gold;
} PlayerStats;

#endif /*PLAYER_STATS_H_*/
