#include <stdio.h>

int main(void)
{
  FILE* fd;
  unsigned int lista[100] = {24, 24, 212, 535, 1232, 2323, [23] = 23, 123};

  fd = fopen("data.bin", "wb");
  // if null cos zrob

  fwrite(lista, sizeof(lista), 1, fd); 

  fclose(fd);

  return 0;
}
