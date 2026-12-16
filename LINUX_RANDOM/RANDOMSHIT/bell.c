#include <stdio.h>

extern int xd;
int atoi_my(char str[]);

int main(void)
{
  
  printf("%d", xd);

  return 0;
}

int atoi_my(char str[])
{
  int i, n;

  n = 0;
  for (i = 0; str[i] >= '0' && str[i] <= '9'; i++)
    n = 10 * n + (str[i] - '0');
  return n;
}

int xd = 40;
