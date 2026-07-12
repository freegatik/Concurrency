//
//  04_deadlock.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// MARK: - Config

#define DEADLOCK 1                           // set 0 to see the fix (consistent lock order)

// MARK: - State

static pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;

// MARK: - Threads

static void *t1(void *_) {
    pthread_mutex_lock(&A); printf("t1 locked A\n"); sleep(1);
    pthread_mutex_lock(&B); printf("t1 locked B\n");
    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
    return NULL;
}

static void *t2(void *_) {
#if DEADLOCK
    pthread_mutex_lock(&B); printf("t2 locked B\n"); sleep(1);
    pthread_mutex_lock(&A); printf("t2 locked A\n");   // waits on A held by t1 → deadlock
#else
    pthread_mutex_lock(&A); printf("t2 locked A\n"); sleep(1);   // fix: same order A → B
    pthread_mutex_lock(&B); printf("t2 locked B\n");
#endif
    pthread_mutex_unlock(&A);
    pthread_mutex_unlock(&B);
    return NULL;
}

// MARK: - Entry

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, t1, NULL);
    pthread_create(&b, NULL, t2, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("done (no deadlock)\n");
    return 0;
}
