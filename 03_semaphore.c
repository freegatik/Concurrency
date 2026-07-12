//
//  03_semaphore.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>

// MARK: - Config

#define THREADS 6

// MARK: - State

static sem_t *sem;                           // macOS: unnamed sem_init unsupported → sem_open

// MARK: - Worker

static void *work(void *arg) {
    long id = (long)arg;
    sem_wait(sem);
    printf("thread %ld entered\n", id);
    sleep(1);
    printf("thread %ld left\n", id);
    sem_post(sem);
    return NULL;
}

// MARK: - Entry

int main(void) {
    sem_unlink("/demo_sem");
    sem = sem_open("/demo_sem", O_CREAT, 0644, 2);   // allow 2 concurrently
    if (sem == SEM_FAILED) { perror("sem_open"); return 1; }

    pthread_t t[THREADS];
    for (long i = 0; i < THREADS; i++) pthread_create(&t[i], NULL, work, (void *)i);
    for (int i = 0; i < THREADS; i++) pthread_join(t[i], NULL);

    sem_close(sem);
    sem_unlink("/demo_sem");
    return 0;
}
