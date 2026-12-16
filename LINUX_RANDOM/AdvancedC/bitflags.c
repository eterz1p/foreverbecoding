#include <stdio.h>

typedef unsigned int t_flag;

// |= to set/enable flags
// ^= if you want to toggle them (rare in this context)
// &= ~ to clear/disable flags (e.g., timer->tuc_flag &= ~TUC_FLAG_STARTED;)/

#define FLAG_A (1 << 0)
#define FLAG_B (1 << 1)
#define FLAG_C (1 << 2)

typedef enum {
  FLAG_D = (1 << 0),
} enum_flags;


void print_flags(unsigned int t_flag)
{
  t_flag ^= FLAG_A;
  t_flag ^= FLAG_A;
  if (t_flag & FLAG_A)
    printf("FLAG A SET!\n");
  if (t_flag & FLAG_B)
    printf("FLAG B SET!\n");
  if (t_flag & FLAG_C)
    printf("FLAG C SET!\n");
}

int main(void)
{
  print_flags(FLAG_A);
  return 0;
}
