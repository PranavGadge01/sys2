// Q7 - SET A: Shared Memory With shmget() — Weather Station
//             Run producer first, then consumer in separate terminal

// --- PRODUCER (writer): writes 5 temperature values ---

#include <stdio.h>
#include <sys/ipc.h>     // IPC key
#include <sys/shm.h>     // shared memory functions
#include <unistd.h>      // sleep()

#define SHM_KEY 1234     // shared key (both programs use same key)
#define SIZE    5        // number of temperature readings

int main_setA_producer() {   // rename to main() when running

    // create shared memory segment
    int shmid = shmget(SHM_KEY, SIZE * sizeof(int), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget failed"); return 1; }

    // attach: get pointer to shared memory
    int *temp = (int *)shmat(shmid, NULL, 0);
    if (temp == (int *)-1) { perror("shmat failed"); return 1; }

    // write 5 temperature readings
    int readings[SIZE] = {22, 25, 19, 30, 28};
    for (int i = 0; i < SIZE; i++) {
        temp[i] = readings[i];           // write to shared memory
        printf("Producer wrote: %d°C\n", temp[i]);
        sleep(1);                        // pause between writes
    }

    shmdt(temp);                         // detach shared memory
    printf("Producer done\n");
    return 0;
}

// --- CONSUMER (reader): reads 5 temperature values ---

int main_setA_consumer() {   // rename to main() when running

    sleep(1);                            // wait for producer to write first

    // attach to existing shared memory (no IPC_CREAT)
    int shmid = shmget(SHM_KEY, SIZE * sizeof(int), 0666);
    if (shmid < 0) { perror("shmget failed"); return 1; }

    int *temp = (int *)shmat(shmid, NULL, 0);  // attach
    if (temp == (int *)-1) { perror("shmat failed"); return 1; }

    for (int i = 0; i < SIZE; i++)
        printf("Consumer read: %d°C\n", temp[i]);   // read temperature

    shmdt(temp);                         // detach
    shmctl(shmid, IPC_RMID, NULL);       // destroy shared memory
    printf("Consumer done, memory freed\n");
    return 0;
}





























































// =============================================================
// Q7 - SET B: Shared Memory + Semaphore Counter (Stock Price)
//             Writer increments, Reader reads same counter
// =============================================================

#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>     // semaphore functions
#include <unistd.h>

#define SHM_KEY2 5678
#define SEM_KEY  9101

// semaphore wait (P operation)
void sem_wait_op(int semid) {
    struct sembuf sb = {0, -1, 0};       // decrement by 1
    semop(semid, &sb, 1);
}

// semaphore signal (V operation)
void sem_signal_op(int semid) {
    struct sembuf sb = {0, +1, 0};       // increment by 1
    semop(semid, &sb, 1);
}

// --- WRITER process ---
int main_setB_writer() {   // rename to main() when running

    int shmid = shmget(SHM_KEY2, sizeof(int), IPC_CREAT | 0666);
    int semid = semget(SEM_KEY,  1, IPC_CREAT | 0666);
    semctl(semid, 0, SETVAL, 1);         // initialize semaphore to 1

    int *price = (int *)shmat(shmid, NULL, 0);
    *price = 0;                          // initialize counter

    for (int i = 1; i <= 10; i++) {
        sem_wait_op(semid);              // lock
        (*price)++;                      // increment stock price
        printf("Writer set price: %d\n", *price);
        sem_signal_op(semid);            // unlock
        usleep(200000);                  // 200ms delay
    }

    shmdt(price);
    return 0;
}

// --- READER process ---
int main_setB_reader() {   // rename to main() when running

    int shmid = shmget(SHM_KEY2, sizeof(int), 0666);
    int semid = semget(SEM_KEY,  1, 0666);

    int *price = (int *)shmat(shmid, NULL, 0);

    for (int i = 0; i < 10; i++) {
        sem_wait_op(semid);              // lock
        printf("Reader sees price: %d\n", *price);   // read price
        sem_signal_op(semid);            // unlock
        usleep(200000);
    }

    shmdt(price);
    shmctl(shmid, IPC_RMID, NULL);       // destroy memory
    semctl(semid, 0, IPC_RMID);          // destroy semaphore
    return 0;
}




// =============================================================
// Q7 - SET C: POSIX Shared Memory With shm_open() (Game Score)
//             Compile with: gcc file.c -lrt
// =============================================================

// --- WRITER: game engine updates score ---

#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>    // mmap(), munmap()
#include <sys/stat.h>
#include <unistd.h>

#define SHM_NAME "/game_score"   // shared memory name

int main_setC_writer() {   // rename to main() when running

    // create POSIX shared memory object
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd < 0) { perror("shm_open failed"); return 1; }

    ftruncate(fd, sizeof(int));          // set size to one int

    // map into address space
    int *score = (int *)mmap(NULL, sizeof(int),
                             PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (score == MAP_FAILED) { perror("mmap failed"); return 1; }

    int values[3] = {100, 200, 300};
    for (int i = 0; i < 3; i++) {
        *score = values[i];              // update score
        printf("Game engine set score: %d\n", *score);
        sleep(1);                        // wait 1 second
    }

    munmap(score, sizeof(int));          // unmap
    close(fd);
    return 0;
}

// --- READER: leaderboard displays score ---

int main_setC_reader() {   // rename to main() when running

    sleep(1);                            // wait for writer to start

    int fd = shm_open(SHM_NAME, O_RDONLY, 0666);  // open existing
    if (fd < 0) { perror("shm_open failed"); return 1; }

    int *score = (int *)mmap(NULL, sizeof(int),
                             PROT_READ, MAP_SHARED, fd, 0);
    if (score == MAP_FAILED) { perror("mmap failed"); return 1; }

    for (int i = 0; i < 3; i++) {
        printf("Leaderboard score: %d\n", *score);  // read score
        sleep(1);
    }

    munmap(score, sizeof(int));          // unmap
    close(fd);
    shm_unlink(SHM_NAME);               // destroy shared memory
    return 0;
}





























































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - System V Shared Memory (shmget):
  shmget() creates a shared memory segment identified by a numeric key.
  shmat() maps the segment into the process's address space (returns pointer).
  Both producer and consumer use the same SHM_KEY to find the same segment.
  shmdt() unmaps it from the process; shmctl(IPC_RMID) deletes the segment.

SET B - Shared Memory + Semaphore:
  semget() creates a semaphore set. semctl(SETVAL,1) initializes it to 1 (mutex).
  sem_wait_op() decrements: if already 0, blocks until another process increments.
  sem_signal_op() increments: wakes a waiting process.
  This prevents both writer and reader reading/writing at the same time (race condition).

SET C - POSIX Shared Memory (shm_open + mmap):
  shm_open() creates a named shared memory object (appears as /dev/shm/game_score).
  ftruncate() sets the size of the object.
  mmap() maps the object into virtual memory — gives a regular pointer to shared data.
  munmap() unmaps; shm_unlink() deletes the named object.
  POSIX shared memory is more portable and cleaner than System V on Linux.
  Compile with -lrt flag on older systems.
*/
