#include <pthread.h>
#include <stdio.h>

void* funcA(void* arg)
{
  while (1)
  {
    printf("A\n");
  }
  return NULL;
}

void* funcB(void* arg)
{
  while (1)
  {
    printf("B\n");
  }
  return NULL;
}

int main(int argc, char* argv[])
{
  pthread_t threadA;
  pthread_t threadB;

  pthread_create(&threadA, NULL, &funcA, NULL);
  pthread_create(&threadB, NULL, &funcB, NULL);

  return 0;
}
