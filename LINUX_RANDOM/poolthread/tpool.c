#include "tpool.h"

#include <pthread.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct tpool_work {

  thread_func_t       func;

  void*               arg;

  struct tpool_work*  next;

} tpool_work_t;

struct tpool {

  tpool_work_t*   work_first;

  tpool_work_t*   work_last;

  pthread_mutex_t work_mutex;

  pthread_cond_t  work_cond;

  pthread_cond_t  working_cond;

  size_t          working_count;

  size_t          thread_count;

  bool            stop;

};

static tpool_work_t* tpool_work_create(thread_func_t func, void* arg);
static void tpool_work_destroy(tpool_work_t* work);
static tpool_work_t* tpool_work_get(tpool_t* tpool);
static void* tpool_worker(void* arg);

static tpool_work_t* tpool_work_create(thread_func_t func, void* arg)
{
  tpool_work_t* work;

  if (func == NULL)
    return NULL;

  work       = malloc(sizeof(*work));
  work->func = func;
  work->arg  = arg;
  work->next = NULL;

  return work;
}

static void tpool_work_destroy(tpool_work_t* work)
{
  if (work == NULL)
    return NULL;
  free(work);
}

static tpool_work_t* tpool_work_get(tpool_t* tpool)
{
  tpool_work_t* work;

  if (tpool == NULL)
    return NULL;

  work = tpool->work_first;
  if (work == NULL)
    return NULL;

  if (work->next == NULL) {
    tpool->work_first = NULL;
    tpool->work_last  = NULL;
  } else {
    tpool->work_first = work->next;
  }

  return work;
}

static void* tpool_worker(void* arg)
{
  tpool_t*      tpool = (tpool_t*)arg;
  tpool_work_t* work;

  while (1) {
    pthread_mutex_lock(&(tpool->work_mutex));

    while (tpool->work_first == NULL && !tpool->stop)
      pthread_cond_wait(&(tpool->work_cond), &(tpool->work_mutex));

    if (tpool->stop)
      break;

    work = tpool_work_get(tpool);
    tpool->working_count++;
    pthread_mutex_unlock(&(tpool->work_mutex));

    if (work != NULL) {
      work->func(work->arg);
      tpool_work_destroy(work);
    }

    pthread_mutex_lock(&(tpool->work_mutex));
    tpool->working_count--;
    if (!tpool->stop && tpool->working_count == 0 && tpool->work_first == NULL)
      pthread_cond_signal(&(tpool->working_cond));
    pthread_mutex_unlock(&(tpool->work_mutex));
  }

  tpool->thread_count--;
  pthread_cond_signal(&(tpool->working_cond));
  pthread_mutex_unlock(&(tpool->work_mutex));
  return NULL;
} 
