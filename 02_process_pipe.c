//
//  02_process_pipe.c
//  Concurrency
//
//  Created by Anton Solovev on 12.07.2026.
//  Copyright © 2026 Anton Solovev. All rights reserved.
//

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// MARK: - Entry

int main(void) {
    int sharedVar = 100;
    int fd[2];
    pipe(fd);                                // fd[0] read end, fd[1] write end

    pid_t pid = fork();                      // child gets a copy of parent memory
    if (pid == 0) {
        // MARK: Child
        sharedVar = 999;                     // parent won't see this — memory is isolated
        close(fd[0]);
        const char *msg = "hello from child process";
        write(fd[1], msg, strlen(msg) + 1);
        close(fd[1]);
        _exit(0);
    } else {
        // MARK: Parent
        close(fd[1]);
        char buf[128] = {0};
        read(fd[0], buf, sizeof(buf) - 1);
        close(fd[0]);
        wait(NULL);
        printf("parent sharedVar = %d (still 100: memory not shared)\n", sharedVar);
        printf("parent got via pipe: \"%s\"\n", buf);
    }
    return 0;
}
