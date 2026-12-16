#include <stdio.h>
#include <string.h>

int save = 0;
int load = 0;

struct something {
  int a;
  int b;
  int c;
};


int sum_something(struct something* smth)
{
  return smth->a + smth->b + smth->c;
}

int main(void)
{
  struct something smth;
  memset(&smth, 0, sizeof(smth));

  if (save)
  {

    smth.a = 69;
    smth.b = 420;
    smth.c = 1337;

    FILE* save_file;
    save_file = fopen("smth.sav", "wb");
    
    if (!save_file)
    {
      perror("fopen");
      return 1;  
    }
    
    int written;
    written = fwrite(&smth, sizeof(smth), 1, save_file);
    if (written != 1)
    {
      perror("fwrite");
      fclose(save_file);
      return 1;
    }
    fclose(save_file);
    puts("Save completed!");
  }
  else
  {
    smth.a = 1;
    smth.b = 2;
    smth.c = 3;

    if (load)
    {
      FILE* save_file;
      save_file = fopen("smth.sav", "rb");
      if (!save_file)
      {
        perror("fopen");    
        return 1;
      }

      int written;
      written = fread(&smth, sizeof(smth), 1, save_file);
      if (written != 1)
      {
        perror("fwrite");
        fclose(save_file);
        return 1;
      }
      
      fclose(save_file);
      puts("Load completed!");

    }
  }

  int sum = sum_something(&smth);
  printf("Sum of smth is: %d\n", sum);

  return 0;
}
