#ifndef SEMAPHORE_H
#define SEMAPHORE_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <unistd.h>

#define SIZE 5
#define SHM_KEY 1234
#define SEM_KEY 5777

#define MUTEX 0
#define FULL  1
#define EMPTY 2

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
    struct seminfo *__buf;
};

void wait_sem(int sid, int sno);
void signal_sem(int sid, int sno);

#endif

#include "semaphore.h"

void wait_sem(int sid, int sno) {
    struct sembuf s;
    s.sem_num = sno;
    s.sem_op = -1;
    s.sem_flg = 0;
    semop(sid, &s, 1);
}

void signal_sem(int sid, int sno) {
    struct sembuf s;
    s.sem_num = sno;
    s.sem_op = 1;
    s.sem_flg = 0;
    semop(sid, &s, 1);
}

#include "semaphore.h"

int main() {
    union semun snum;
    int sid, in = 0, num, *buf, s, i;
    unsigned short a[3];

    // Create Shared Memory
    s = shmget(SHM_KEY, sizeof(int) * SIZE, IPC_CREAT | 0666);
    if (s == -1) { perror("shmget"); exit(1); }

    buf = (int *)shmat(s, NULL, 0);
    if (buf == (int *)-1) { perror("shmat"); exit(1); }

    // Create Semaphore Set (3 semaphores: MUTEX, FULL, EMPTY)
    sid = semget(SEM_KEY, 3, IPC_CREAT | 0666);
    if (sid == -1) { perror("semget"); exit(1); }

    // Initialize semaphores
    a[MUTEX] = 1;      // Binary semaphore for critical section
    a[FULL]  = 0;      // Count of filled slots
    a[EMPTY] = SIZE;   // Count of empty slots
    snum.array = a;
    semctl(sid, 0, SETALL, snum);

    printf("Producer started. Producing %d items...\n", SIZE * 2);

    for (i = 0; i < SIZE * 2; i++) {
        printf("Enter data item %d: ", i + 1);
        scanf("%d", &num);

        wait_sem(sid, EMPTY);
        wait_sem(sid, MUTEX);

        buf[in % SIZE] = num;
        in++;

        signal_sem(sid, MUTEX);
        signal_sem(sid, FULL);
    }

    shmdt(buf);
    return 0;
}
