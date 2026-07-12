//
//  01_thread_race_mutex.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <pthread.h>

// MARK: - Config

#define THREADS 8
#define ITERS   1000000

// MARK: - Shared state

static long counterRacy = 0;
static long counterSafe = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// MARK: - Worker

static void *work(void *arg) {
    for (int i = 0; i < ITERS; i++) {
        counterRacy++;                       // data race: unsynchronized read-modify-write

        pthread_mutex_lock(&lock);
        counterSafe++;                       // critical section
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

// MARK: - Entry

int main(void) {
    pthread_t t[THREADS];
    for (int i = 0; i < THREADS; i++) pthread_create(&t[i], NULL, work, NULL);
    for (int i = 0; i < THREADS; i++) pthread_join(t[i], NULL);

    long expected = (long)THREADS * ITERS;
    printf("expected : %ld\n", expected);
    printf("racy     : %ld\n", counterRacy);
    printf("safe     : %ld\n", counterSafe);
    return 0;
}
