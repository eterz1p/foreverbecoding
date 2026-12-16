#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

extern void func1(void);
extern void func2(void);
extern void func3(void);
extern void func4(void);

typedef void (*function)(void);

typedef struct node_s {

  function       func;

  struct node_s* next;
  
} node_t;

typedef struct fifo_s {

  node_t* first;

  node_t* last;

  size_t  count;

} fifo_t;

static fifo_t* fifo_create()
{
  fifo_t* fifo = malloc(sizeof(*fifo));

  if (fifo == NULL) {
    perror("malloc failed!");
    return NULL;
  }

  fifo->first = NULL;
  fifo->last  = NULL;
  fifo->count = 0;

  return fifo;
}

int queue_add(fifo_t* fifo, function func)
{
  if (fifo == NULL) {
    return 1;
  }

  node_t* new_node = malloc(sizeof(*new_node));
  if (new_node == NULL) {
    return 1;
  }

  new_node->func = func;
  new_node->next = NULL;

  if (fifo->count == 0 || (fifo->first == NULL && fifo->last == NULL))
  {
    fifo->first = new_node;

    fifo->last = new_node;
  }
  else
  {
    fifo->last->next = new_node;

    fifo->last = new_node;
  }

  fifo->count++;

  return 0;
}

// shoudl return function when popped???
void queue_pop(fifo_t* fifo)
{
  if (fifo->count == 0 || (fifo->first == NULL && fifo->last == NULL)) {
    // nothing to pop
    return;
  }

  node_t* old_first = fifo->first;
  fifo->first = fifo->first->next;
  free(old_first);

  if (fifo->first == NULL)
      fifo->last = NULL;

  fifo->count--;

  // if (fifo->count == 1 || (fifo->first == fifo->last))
  // {
  //   free(fifo->first);
  //   fifo->last  = NULL;
  //   fifo->first = NULL;
  // }
  // else
  // {
  //   node_t* isreali_false_flag;

  //   isreali_false_flag = fifo->first->next; //cache the next
  //   free(fifo->first);
  //   fifo->first = isreali_false_flag;
  // }

  // fifo->count--;
}

int main(void)
{
  fifo_t* fifo = fifo_create();
  printf("FIRST: %p, LAST: %p, COUNT: %zu\n", fifo->first, fifo->last, fifo->count);
  queue_add(fifo, func1);
  queue_add(fifo, func2);
  queue_add(fifo, func3);

  printf("FIRST: %p, LAST: %p, COUNT: %zu\n", fifo->first, fifo->last, fifo->count);

  queue_pop(fifo);

  printf("FIRST: %p, LAST: %p, COUNT: %zu\n", fifo->first, fifo->last, fifo->count);

  queue_pop(fifo);

  printf("FIRST: %p, LAST: %p, COUNT: %zu\n", fifo->first, fifo->last, fifo->count);

  queue_pop(fifo);

  printf("FIRST: %p, LAST: %p, COUNT: %zu\n", fifo->first, fifo->last, fifo->count);

  return 0;
}