#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

struct char_print_param {
  
  int count;

  char c;

};

void* print_char(void* params)
{
  struct char_print_param* p = (struct char_print_param*)params;
  int i;

  for (i = 0; i < p->count; i++)
  {
    fputc(p->c, stderr);
  }
  int gel = 101;
  return (void*)gel;
}


int main(void)
{
  pthread_t thread1_id;
  pthread_t thread2_id;
  
  struct char_print_param params_thread1;
  struct char_print_param params_thread2;

  params_thread1.c = '1';
  params_thread2.c = '2';
  params_thread1.count = 100;
  params_thread2.count = 200;

  pthread_create(&thread1_id, NULL, &print_char, &params_thread1);

  pthread_create(&thread2_id, NULL, &print_char, &params_thread2);

  int return1;
  int return2;
  
  pthread_join(thread1_id, (void*)&return1);
  pthread_join(thread2_id, (void*)&return2);

  printf("DONE! %d, %d", return1,  return2);
  
  return 0;
}
