//
//  06_atomic.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>

// MARK: - Config

#define THREADS 8
#define ITERS   1000000

// MARK: - State

static long        plain = 0;                // non-atomic counter
static atomic_long atom  = 0;

// MARK: - Worker

static void *work(void *_) {
    for (int i = 0; i < ITERS; i++) {
        plain++;                             // lost updates under contention
        atomic_fetch_add(&atom, 1);          // indivisible read-modify-write
    }
    return NULL;
}

// MARK: - Entry

int main(void) {
    pthread_t t[THREADS];
    for (int i = 0; i < THREADS; i++) pthread_create(&t[i], NULL, work, NULL);
    for (int i = 0; i < THREADS; i++) pthread_join(t[i], NULL);

    printf("expected : %ld\n", (long)THREADS * ITERS);
    printf("plain    : %ld\n", plain);
    printf("atomic   : %ld\n", (long)atom);
    return 0;
}
