#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

 // Bubble sort.
    // for (int i = 0; i < ARRAY_SIZE; i++) {
    //     for (int k = 0; k < ARRAY_SIZE - i - 1; k++) {
    //
    //         if (array[k] > array[k+1]) {
    //             int temp = array[k]; 
    //             array[k] = array[k+1];
    //             array[k+1] = temp;
    //         }
    //
    //     } 
    // }

// BUBBLE SORT //
// An example of bubble sort. Starting from the beginning of the list,
// compare every adjacent pair, swapping their position if they are not in the right order
// (the latter one is smaller than the former one).
// After each iteration, one less element (the last one) needs to be compared 
// until there are no more elements left to be compared


void print_array(int array[], size_t size)
{
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    putchar('\n');
}

#define ARRAY_SIZE 50000
#define LIST_NUM 8
typedef struct {
    int array[ARRAY_SIZE];
} LIST;
LIST lists[LIST_NUM];

void* thread_bubble(void *arg) {
    int thread_id = *(int*)arg;
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        for (int k = 0; k < ARRAY_SIZE - i - 1; k++) {
    
            if (lists[thread_id].array[k] > lists[thread_id].array[k+1]) {
                int temp = lists[thread_id].array[k]; 
                lists[thread_id].array[k] = lists[thread_id].array[k+1];
                lists[thread_id].array[k+1] = temp;
            }
    
        } 
    }

    return NULL;
}

int main(void)
{
#ifdef THREADS
    printf("THREADS\n");
    fflush(stdout);
#else
    printf("SINGLE\n");
    fflush(stdout);
#endif
    srand(time(NULL));
    int num_threads = LIST_NUM;
    pthread_t threads[num_threads];
    int       thread_ids[num_threads];
    
    // populate list.
    for (int i = 0; i < LIST_NUM; i++) {
        for (int j = 0; j < ARRAY_SIZE; j++) {
            lists[i].array[j] = rand();
        }
    }

#ifdef THREADS
    for (int i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, thread_bubble, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            exit(1);
        }
    }

    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }

#else

    for (int i = 0; i < LIST_NUM; i++) {
        
        for (int j = 0; j < ARRAY_SIZE; j++) {
            for (int k = 0; k <  ARRAY_SIZE - j - 1; k++) {
                
                if (lists[i].array[k] > lists[i].array[k+1]) {

                    int temp = lists[i].array[k]; 
                    lists[i].array[k] = lists[i].array[k+1];
                    lists[i].array[k+1] = temp;

                }


            }
        }


    }

#endif /* THREADS */

    return 0;
}

// MUTEX EXAMPLE
// int counter = 0;
// pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
//
// void *increment(void *arg) {
//     for (int i = 0; i < 1000000; i++) {
//         pthread_mutex_lock(&lock);
//         counter++;
//         pthread_mutex_unlock(&lock);
//     }
//     return NULL;
// }
//
// int main(void) {
//     pthread_t t1, t2;
//
//     pthread_create(&t1, NULL, increment, NULL);
//     pthread_create(&t2, NULL, increment, NULL);
//
//     pthread_join(t1, NULL);
//     pthread_join(t2, NULL);
//
//     printf("Counter: %d\n", counter);  // Should be 2000000
//     return 0;
// }

