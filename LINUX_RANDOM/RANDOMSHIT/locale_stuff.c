#include <locale.h>
#include <stdlib.h>
#include <limits.h>
#include <stddef.h>
#include <signal.h>
#include <wchar.h>
#include <stdio.h>
#include <wchar.h>

void do_this(void)
{
  printf("EXIT!");
}

int main(void)
{
  printf("%s\n", setlocale(LC_ALL, ""));

  struct lconv *x = localeconv();
  
  printf("%s, %d", x->currency_symbol, CHAR_MAX);  

  printf("SIZE OF: %zu", sizeof(wchar_t));

  wchar_t* hello = L"Hello";
  wchar_t one = L'a';

  atexit(do_this);
  

  while (1)
  {
    printf("%c", getchar());
  }

  signal(SIGINT, SIG_IGN);
  printf("HERE WE ARE!\n");
  return 0;
}
