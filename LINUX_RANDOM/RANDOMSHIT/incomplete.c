#include <stdio.h>

struct first {
  char* msg;
  struct second* s;
};

struct second {
  char* msg;
  struct first* f;
};

int main(void)
{
  struct first f;
  struct second s;

  f.msg = "IM FIRST";
  s.msg = "IM SECOND";
  f.s = &s;
  s.f = &f;

  void* my_wariat;
  my_wariat = &f;
  while (1)
  {
    struct first* f_ptr = (struct first*)my_wariat;  
    printf("%s", f_ptr->msg);
    my_wariat = f_ptr->s;
    struct second* f_sec = (struct second*)my_wariat;
    printf("%s", f_sec->msg);
    my_wariat = f_sec->f;
  }



  return 0;
}
