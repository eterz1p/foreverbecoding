#include "myslist.h"

#include <stdlib.h>
#include <stdio.h>

int main(void)
{

  MySListEntry* xd = NULL;

  int x = 10;
  int a = 20;
  int c = 30;
  my_slist_prepend(&xd, &x);
  my_slist_prepend(&xd, &a);
  my_slist_prepend(&xd, &c);

  printf("before free= %u\n", my_slist_length(xd));

  my_slist_free(&xd);

  printf("after free= %u\n", my_slist_length(xd));


  return 0;
}


  // SListEntry* slist;
  // slist = NULL;

  // unsigned int l = slist_length(slist);
  // printf("list length= %u\n", l);

  // int x = 10;
  // SListEntry* new_entry = slist_append(&slist, &x);
  // if (!new_entry) {
  //   exit(1);
  // }

  // l = slist_length(slist);
  // printf("list length= %u\n", l);