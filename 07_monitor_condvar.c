//
//  07_monitor_condvar.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// MARK: - Config

#define CAP 5

// MARK: - Monitor state

static int buffer[CAP];
static int count = 0;
static pthread_mutex_t m        = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  notFull  = PTHREAD_COND_INITIALIZER;
static pthread_cond_t  notEmpty = PTHREAD_COND_INITIALIZER;

// MARK: - Producer

static void *producer(void *_) {
    for (int i = 1; i <= 10; i++) {
        pthread_mutex_lock(&m);
        while (count == CAP) pthread_cond_wait(&notFull, &m);   // while guards lost wakeup
        buffer[count++] = i;
        printf("produced %d (size %d)\n", i, count);
        pthread_cond_signal(&notEmpty);
        pthread_mutex_unlock(&m);
        usleep(100000);
    }
    return NULL;
}

// MARK: - Consumer

static void *consumer(void *_) {
    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&m);
        while (count == 0) pthread_cond_wait(&notEmpty, &m);
        int v = buffer[--count];
        printf("           consumed %d (size %d)\n", v, count);
        pthread_cond_signal(&notFull);
        pthread_mutex_unlock(&m);
        usleep(250000);
    }
    return NULL;
}

// MARK: - Entry

int main(void) {
    pthread_t p, c;
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    return 0;
}
