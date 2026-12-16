#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct chunk_info_s {
  
  size_t start;

  size_t length;

} chunk_info;

typedef struct chunk_s {
  
  size_t count;

  chunk_info* chunk_info;

} chunked_data;

void chunkify(int *arr, int n, int chunk_size) {
    for (int i = 0; i < n; i += chunk_size) {
        printf("Chunk: ");
        for (int j = i; j < i + chunk_size && j < n; j++) {
            printf("%d ", arr[j]);
        }
        printf("\n");
    }
}

chunked_data* chunkify_array(int* arr, size_t lenght, size_t chunk_size)
{
  chunked_data* chunks;
  size_t chunk_count = 0;

  chunks = malloc(sizeof(*chunks));

  for (size_t i = 0; i < lenght; i += chunk_size)
  { 
    for (int j = i; j < i + chunk_size && j < lenght; j++)
    {
          
    }
  }
}


void* sum_it_up(void* arg);
static int* get_random_array(size_t size);

int main(void)
{
  clock_t start;
  clock_t end;
  double time_elapsed;
  size_t arr_size;

  pthread_t threads[10];

  srand(time(NULL));
  arr_size = 100; // 100 000 000




  start = clock();

  int* heap_array = get_random_array(arr_size);
  if (heap_array == NULL)
    return 1;

  end = clock();
  time_elapsed = (double)(end - start) / CLOCKS_PER_SEC; 
  printf("Execution time: %f s\n", time_elapsed);

  chunkify(heap_array, arr_size, 10);  
  





  free(heap_array);
  return 0;
}

void* sum_it_up(void* arg)
{
  
}

static int* get_random_array(size_t size)
{
  int* heap_array = malloc(size * sizeof(int));

  if (heap_array == NULL) {
    perror("malloc failed!");
    return NULL;
  }

  for (size_t i = 0; i < size; i++)
  {
    int r = rand(); // between 0 and RAND_MAX  
    heap_array[i] = r; 
  }

  return heap_array;
}
