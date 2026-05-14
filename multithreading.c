// Q4 - SET A: Array Sum Split Across 4 Threads

#include <stdio.h>
#include <pthread.h>     // thread functions

#define SIZE    100      // total array size
#define THREADS 4        // number of threads
#define CHUNK   25       // each thread handles 25 elements

int arr[SIZE];           // shared array of transactions
long part_sum[THREADS];  // each thread stores its partial sum

// thread function: sum one chunk
void *sum_chunk(void *arg) {
    int id = *(int *)arg;            // get thread index
    int start = id * CHUNK;          // start index for this thread
    int end   = start + CHUNK;       // end index (exclusive)

    part_sum[id] = 0;
    for (int i = start; i < end; i++)
        part_sum[id] += arr[i];      // accumulate sum

    return NULL;
}

int main_setA_Q4() {    // rename to main() when running

    pthread_t tid[THREADS];          // thread IDs
    int ids[THREADS];                // thread index array

    // fill array with values 1..100
    for (int i = 0; i < SIZE; i++)
        arr[i] = i + 1;              // initialize array

    // create 4 threads
    for (int i = 0; i < THREADS; i++) {
        ids[i] = i;
        pthread_create(&tid[i], NULL, sum_chunk, &ids[i]);  // spawn thread
    }

    // wait for all threads to finish
    for (int i = 0; i < THREADS; i++)
        pthread_join(tid[i], NULL);  // join thread

    // combine partial sums
    long total = 0;
    for (int i = 0; i < THREADS; i++)
        total += part_sum[i];        // add each chunk sum

    printf("Total sum: %ld\n", total);   // expected 5050
    return 0;
}



















































































// Q4 - SET B: Race Condition Demo, Then Fix With Mutex


#include <stdio.h>
#include <pthread.h>

#define ITERATIONS 5000

int counter = 0;                     // shared counter
pthread_mutex_t lock;                // mutex for protection

// thread WITHOUT mutex (demonstrates race condition)
void *increment_unsafe(void *arg) {
    for (int i = 0; i < ITERATIONS; i++)
        counter++;                   // unsafe increment (race!)
    return NULL;
}

// thread WITH mutex (safe increment)
void *increment_safe(void *arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&lock);   // lock before critical section
        counter++;                   // safe increment
        pthread_mutex_unlock(&lock); // unlock after
    }
    return NULL;
}

int main_setB_Q4() {    // rename to main() when running

    pthread_t t1, t2;

    // --- PART 1: without mutex (wrong result) ---
    counter = 0;
    pthread_create(&t1, NULL, increment_unsafe, NULL);
    pthread_create(&t2, NULL, increment_unsafe, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Without mutex: %d (expected 10000)\n", counter);  // likely wrong

    // --- PART 2: with mutex (correct result) ---
    counter = 0;
    pthread_mutex_init(&lock, NULL);  // initialize mutex
    pthread_create(&t1, NULL, increment_safe, NULL);
    pthread_create(&t2, NULL, increment_safe, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("With mutex:    %d (expected 10000)\n", counter);  // always correct

    pthread_mutex_destroy(&lock);     // cleanup mutex
    return 0;
}




// =============================================================
// Q4 - SET C: 3 Threads Print Headlines With and Without Mutex
// =============================================================

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>      // usleep()

pthread_mutex_t print_lock;          // optional serializing mutex
int use_mutex = 0;                   // toggle: 0=no mutex, 1=mutex

// each thread prints 5 "headlines"
void *print_headlines(void *arg) {
    char *source = (char *)arg;      // get source name

    for (int i = 1; i <= 5; i++) {
        if (use_mutex) pthread_mutex_lock(&print_lock);   // lock if needed

        printf("[%s] Headline #%d\n", source, i);         // print headline

        if (use_mutex) pthread_mutex_unlock(&print_lock); // unlock if needed

        usleep(100000);              // wait 100ms between prints
    }
    return NULL;
}

int main_setC_Q4() {    // rename to main() when running

    pthread_t t1, t2, t3;
    pthread_mutex_init(&print_lock, NULL);   // initialize mutex

    // --- PART 1: no mutex, interleaved output ---
    use_mutex = 0;
    printf("--- Without Mutex (interleaved) ---\n");
    pthread_create(&t1, NULL, print_headlines, "BBC");
    pthread_create(&t2, NULL, print_headlines, "CNN");
    pthread_create(&t3, NULL, print_headlines, "Reuters");
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    // --- PART 2: with mutex, serialized output ---
    use_mutex = 1;
    printf("\n--- With Mutex (serialized) ---\n");
    pthread_create(&t1, NULL, print_headlines, "BBC");
    pthread_create(&t2, NULL, print_headlines, "CNN");
    pthread_create(&t3, NULL, print_headlines, "Reuters");
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    pthread_mutex_destroy(&print_lock);      // cleanup
    return 0;
}
























































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - Parallel Array Sum:
  pthread_create() spawns a new thread running the given function.
  Each thread gets its own index (id) to know which 25-element chunk to sum.
  pthread_join() blocks until that thread finishes — ensures all done before totaling.
  part_sum[] stores each thread's result separately to avoid conflicts.

SET B - Race Condition + Mutex Fix:
  A race condition happens when two threads read-modify-write the same variable
  simultaneously. Thread A reads counter=5, Thread B reads counter=5,
  both write 6 — one increment is lost. Result is less than 10000.
  pthread_mutex_lock() makes only one thread enter the critical section at a time.
  With mutex: counter is always exactly 10000.

SET C - Interleaved vs Serialized Output:
  Without mutex: OS schedules threads freely → output lines mix unpredictably.
  With mutex: only one thread prints at a time → output is grouped by source.
  usleep(100000) = 100ms sleep, gives other threads a chance to run.
  This demonstrates that mutex trades parallelism for predictability/safety.

Compile all with: gcc filename.c -lpthread -o out
*/
