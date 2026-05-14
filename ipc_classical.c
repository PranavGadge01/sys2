// Q8 - SET A: Producer-Consumer With Semaphores (Bakery: 1 Baker, 3 Customers)

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>   // sem_t, sem_init, sem_wait, sem_post
#include <unistd.h>

#define MAX_SHELF 5      // shelf capacity
#define ITEMS     10     // total items to produce

sem_t empty_slots;       // counts empty slots on shelf
sem_t full_slots;        // counts filled slots on shelf
sem_t mutex;             // mutual exclusion for shelf access

int shelf  = 0;          // current items on shelf
int produced = 0;        // total produced count

// baker: produces items and puts on shelf
void *baker(void *arg) {
    while (1) {
        sem_wait(&empty_slots);          // wait for empty slot
        sem_wait(&mutex);                // enter critical section

        if (produced >= ITEMS) {
            sem_post(&mutex);
            sem_post(&full_slots);       // wake customers to exit
            break;
        }

        shelf++;
        produced++;
        printf("Baker added item. Shelf: %d\n", shelf);   // item added

        sem_post(&mutex);                // exit critical section
        sem_post(&full_slots);           // signal item available
        usleep(300000);                  // bake delay
    }
    return NULL;
}

// customer: takes item from shelf
void *customer(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < 3; i++) {       // each customer takes 3 items
        sem_wait(&full_slots);           // wait for item
        sem_wait(&mutex);                // enter critical section

        if (shelf <= 0) {
            sem_post(&mutex);
            sem_post(&full_slots);
            break;
        }

        shelf--;
        printf("Customer %d took item. Shelf: %d\n", id, shelf);

        sem_post(&mutex);                // exit critical section
        sem_post(&empty_slots);          // signal slot freed
        usleep(500000);                  // consume delay
    }
    return NULL;
}

int main_setA_Q8() {    // rename to main() when running

    sem_init(&empty_slots, 0, MAX_SHELF);   // 5 empty slots
    sem_init(&full_slots,  0, 0);           // 0 full slots
    sem_init(&mutex,       0, 1);           // mutex = 1 (unlocked)

    pthread_t baker_t, cust[3];
    int ids[3] = {1, 2, 3};

    pthread_create(&baker_t,  NULL, baker,    NULL);
    pthread_create(&cust[0],  NULL, customer, &ids[0]);
    pthread_create(&cust[1],  NULL, customer, &ids[1]);
    pthread_create(&cust[2],  NULL, customer, &ids[2]);

    pthread_join(baker_t, NULL);
    for (int i = 0; i < 3; i++) pthread_join(cust[i], NULL);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    sem_destroy(&mutex);

    printf("All done. No item consumed twice.\n");
    return 0;
}










































































// =============================================================
// Q8 - SET B: Dining Philosophers (3 Philosophers, 3 Forks, No Deadlock)
// =============================================================

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define PHILS 3                          // number of philosophers

pthread_mutex_t fork_lock[PHILS];        // each fork is a mutex

void *philosopher(void *arg) {
    int id = *(int *)arg;
    int left  = id;                      // left fork index
    int right = (id + 1) % PHILS;       // right fork index

    for (int meal = 0; meal < 3; meal++) {   // eat 3 times

        printf("Philosopher %d is thinking\n", id);
        usleep(200000);                  // think for a bit

        // deadlock prevention: one philosopher picks right fork first
        if (id == PHILS - 1) {
            pthread_mutex_lock(&fork_lock[right]);   // right first (odd one)
            pthread_mutex_lock(&fork_lock[left]);
        } else {
            pthread_mutex_lock(&fork_lock[left]);    // left first (others)
            pthread_mutex_lock(&fork_lock[right]);
        }

        printf("Philosopher %d is eating (meal %d)\n", id, meal + 1);
        usleep(300000);                  // eat for a bit

        pthread_mutex_unlock(&fork_lock[left]);   // put down forks
        pthread_mutex_unlock(&fork_lock[right]);
    }

    printf("Philosopher %d finished all meals\n", id);
    return NULL;
}

int main_setB_Q8() {    // rename to main() when running

    pthread_t tid[PHILS];
    int ids[PHILS];

    for (int i = 0; i < PHILS; i++)
        pthread_mutex_init(&fork_lock[i], NULL);   // init each fork

    for (int i = 0; i < PHILS; i++) {
        ids[i] = i;
        pthread_create(&tid[i], NULL, philosopher, &ids[i]);   // create philosopher
    }

    for (int i = 0; i < PHILS; i++) pthread_join(tid[i], NULL);

    for (int i = 0; i < PHILS; i++)
        pthread_mutex_destroy(&fork_lock[i]);   // cleanup

    return 0;
}




// =============================================================
// Q8 - SET C: Readers-Writers Problem (2 Readers, 1 Writer)
// =============================================================

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t write_lock;        // only one writer at a time
sem_t mutex_rc;          // protect reader_count
int reader_count = 0;    // how many readers are reading
int shared_data  = 0;    // the shared resource

void *writer(void *arg) {
    for (int i = 0; i < 3; i++) {
        sem_wait(&write_lock);           // exclusive write access

        shared_data = i * 10;            // write new value
        printf("Writer wrote: %d\n", shared_data);
        usleep(400000);                  // writing delay

        sem_post(&write_lock);           // release write access
        usleep(200000);
    }
    return NULL;
}

void *reader(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < 3; i++) {
        // entry: increment reader count
        sem_wait(&mutex_rc);
        reader_count++;
        if (reader_count == 1)
            sem_wait(&write_lock);       // first reader blocks writer
        sem_post(&mutex_rc);

        printf("Reader %d read: %d\n", id, shared_data);  // read value
        usleep(200000);

        // exit: decrement reader count
        sem_wait(&mutex_rc);
        reader_count--;
        if (reader_count == 0)
            sem_post(&write_lock);       // last reader releases writer
        sem_post(&mutex_rc);

        usleep(300000);
    }
    return NULL;
}

int main_setC_Q8() {    // rename to main() when running

    sem_init(&write_lock, 0, 1);         // writer semaphore = 1
    sem_init(&mutex_rc,   0, 1);         // reader count mutex = 1

    pthread_t w, r1, r2;
    int ids[2] = {1, 2};

    pthread_create(&w,  NULL, writer, NULL);
    pthread_create(&r1, NULL, reader, &ids[0]);
    pthread_create(&r2, NULL, reader, &ids[1]);

    pthread_join(w,  NULL);
    pthread_join(r1, NULL);
    pthread_join(r2, NULL);

    sem_destroy(&write_lock);
    sem_destroy(&mutex_rc);
    return 0;
}













































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - Producer-Consumer:
  Three semaphores: empty (how many slots free), full (how many items ready), mutex.
  Baker does: wait(empty) → lock → add item → unlock → post(full).
  Customer does: wait(full) → lock → take item → unlock → post(empty).
  mutex ensures only one thread touches 'shelf' at a time.
  Without mutex, two customers could read shelf=1 simultaneously and both take it.

SET B - Dining Philosophers:
  Each fork is a pthread_mutex. Philosopher locks left then right fork to eat.
  Deadlock scenario: all pick left fork simultaneously → all wait for right forever.
  Fix: last philosopher picks RIGHT fork first — breaks the circular wait.
  All 3 philosophers eat at least 3 times each, verifying no starvation.

SET C - Readers-Writers:
  Multiple readers can read simultaneously (no data corruption).
  Writer needs exclusive access — no reader or writer can be active.
  reader_count tracks how many are reading. First reader locks writer out.
  Last reader unlocks write_lock so writer can proceed.
  mutex_rc protects reader_count itself from concurrent modification.

Compile all with: gcc filename.c -lpthread -o out
*/
