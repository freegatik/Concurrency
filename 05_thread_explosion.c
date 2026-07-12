//
//  05_thread_explosion.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

// MARK: - Worker

static void *idle(void *_) { sleep(60); return NULL; }   // blocked thread (simulated I/O)

// MARK: - Entry

int main(void) {
    pthread_t t;
    int created = 0;

    for (int i = 0; i < 100000; i++) {
        int rc = pthread_create(&t, NULL, idle, NULL);
        if (rc != 0) {
            printf("\npthread_create failed at thread %d: %s\n", i, strerror(rc));
            break;
        }
        pthread_detach(t);
        created++;
        if (created % 500 == 0) printf("threads created: %d\n", created);
    }

    printf("total created: %d\n", created);
    return 0;
}
