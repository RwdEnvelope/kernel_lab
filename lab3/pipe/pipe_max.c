#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <errno.h>

#define BUF_SIZE 1024

int main() {
    int pipefd[2];
    pid_t pid;
    char buffer[BUF_SIZE];
    int total_written = 0;
    int ret;
    memset(buffer, 'A', BUF_SIZE);

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { 
        close(pipefd[1]);
        printf("Child (Reader) started. Reading from pipe...\n\n");

        while (1) {
            sleep(1);
            
            ssize_t r = read(pipefd[0], buffer, BUF_SIZE);
            if (r > 0) {
                printf("  [Reader] Read %zd bytes. Pipe buffer freed.\n", r);
            } else if (r == 0) {
                printf("  [Reader] Pipe closed.\n");
                break;
            } else {
                perror("read");
                break;
            }
        }
        close(pipefd[0]);
        exit(0);
    } else { 
        close(pipefd[0]); 
        printf("Parent (Writer): Start writing to pipe...\n");
        sleep(3);
        while (1) {
            ret = write(pipefd[1], buffer, BUF_SIZE);
            if (ret == -1) {
                perror("write (Pipe Full?)");
                printf("Total bytes written so far: %d\n", total_written);
                break;
            }
            
            total_written += ret;
            printf("Parent wrote %d bytes. Total: %d\n", ret, total_written);
        }

        wait(NULL);
        close(pipefd[1]);
    }

    return 0;
}
