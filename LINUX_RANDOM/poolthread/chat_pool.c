#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

// Simple shared data structure
struct shared_data {
    int counter;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
    bool ready;
};

struct shared_data data = {0, PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, false};

// Example 1: Basic mutex usage
void* worker_thread(void* arg) {
    int thread_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        // LOCK the mutex before accessing shared data
        pthread_mutex_lock(&data.mutex);
        
        printf("Thread %d: counter was %d, incrementing...\n", thread_id, data.counter);
        data.counter++;  // This is now safe from race conditions
        
        // UNLOCK when done
        pthread_mutex_unlock(&data.mutex);
        
        usleep(100000); // Sleep 0.1 seconds
    }
    return NULL;
}

// Example 2: Condition variable - waiting thread
void* waiting_thread(void* arg) {
    pthread_mutex_lock(&data.mutex);
    
    printf("Waiting thread: Waiting for ready signal...\n");
    
    // Wait until data.ready becomes true
    while (!data.ready) {
        printf("Waiting thread: Still waiting...\n");
        // This releases mutex and waits, then re-acquires mutex when woken
        pthread_cond_wait(&data.condition, &data.mutex);
    }
    
    printf("Waiting thread: Got the signal! ready = %s\n", data.ready ? "true" : "false");
    
    pthread_mutex_unlock(&data.mutex);
    return NULL;
}

// Example 3: Condition variable - signaling thread
void* signaling_thread(void* arg) {
    sleep(2); // Wait 2 seconds
    
    pthread_mutex_lock(&data.mutex);
    
    printf("Signaling thread: Setting ready to true\n");
    data.ready = true;
    
    // Wake up one thread waiting on this condition
    pthread_cond_signal(&data.condition);
    
    pthread_mutex_unlock(&data.mutex);
    return NULL;
}

// Example 4: What happens WITHOUT mutex (dangerous!)
void* unsafe_thread(void* arg) {
    int thread_id = *(int*)arg;
    
    // NO MUTEX - this can cause race conditions!
    for (int i = 0; i < 1000; i++) {
        data.counter++; // Multiple threads doing this = unpredictable results!
    }
    return NULL;
}

int main() {
    pthread_t threads[3];
    int thread_ids[] = {1, 2, 3};
    
    printf("=== Example 1: Safe counter with mutex ===\n");
    data.counter = 0;
    
    // Create threads that safely increment counter
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, worker_thread, &thread_ids[i]);
    }
    
    // Wait for threads to finish
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Final counter value: %d\n\n", data.counter);
    
    printf("=== Example 2 & 3: Condition variables ===\n");
    data.ready = false;
    
    // Create waiting thread
    pthread_create(&threads[0], NULL, waiting_thread, NULL);
    
    // Create signaling thread
    pthread_create(&threads[1], NULL, signaling_thread, NULL);
    
    // Wait for both to finish
    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);
    
    printf("\n=== Example 4: Unsafe access (race condition) ===\n");
    printf("Note: This might work sometimes but is unpredictable!\n");
    data.counter = 0;
    
    // Create threads that unsafely access counter
    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, unsafe_thread, &thread_ids[i]);
    }
    
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Unsafe counter result: %d (should be 2000, but might not be!)\n", data.counter);
    
    return 0;
}

/*
KEY POINTS:

1. pthread_mutex_lock(&mutex):
   - If mutex is available: locks it and continues
   - If mutex is locked by another thread: BLOCKS/WAITS until available
   - Only ONE thread can hold the lock at a time

2. pthread_mutex_unlock(&mutex):
   - Releases the lock
   - Wakes up one waiting thread (if any)

3. pthread_cond_wait(&cond, &mutex):
   - Atomically: unlocks mutex + waits for signal
   - When signaled: re-locks mutex + continues
   - MUST be called while holding the mutex!

4. pthread_cond_signal(&cond):
   - Wakes up ONE thread waiting on this condition
   - Use pthread_cond_broadcast() to wake ALL waiting threads

5. The mutex doesn't magically protect the struct!
   - It only works if ALL threads agree to lock before accessing shared data
   - It's a programming convention, not automatic protection
*/
