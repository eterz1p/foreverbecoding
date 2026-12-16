#include <pthread.h>
#include <stdio.h>

#define LIMIT 1000
static int counter = 0;

/* Prints x’s to stderr.  The parameter is unused.  Does not return.  */
void* print_xs (void* unused)
{
while (counter < LIMIT)  {
  fputs ("x\n", stderr);
  counter++;
}
return NULL;
}
/* The main program.  */
int main ()
{
pthread_t thread_id;
/* Create a new thread.  The new thread will run the print_xs
function.  */
pthread_create (&thread_id, NULL, &print_xs, NULL);
/* Print o’s continuously to stderr.  */
while (counter < LIMIT) {
  fputs ("o\n", stderr);
  counter++;
}
printf("%lu", thread_id);
return 0;
}
