#include <stdio.h>

typedef enum {
  GOBLIN = 0, WOLF, DOG, BANDIT
} mosters_t;

typedef struct monster_stats_s {
  
  int health;
  int loot_prcnt;
  int attack_dmg;

} Monster_stats;


Monster_stats stat_lookup[] = {
  [GOBLIN] = {10, 15, 5},
  [WOLF] = {100, 20, 20},
  [DOG] = {15, 15, 15},
  [BANDIT] = {23, 32, 12},
};  


typedef enum {
  RING, SWORD, ARMOR, SHIELD,
} item_type;

typedef struct
item_properties_s {
  
  int werable;
  int magical;
  int costam;

} Item_properties;



typedef struct
item_stats_s {
  
  char name[32];
  Item_properties properties;

} Item_stats;

int main(void)
{
  printf("===Welcome to my shop!===\n"); 
  return 0;
}

