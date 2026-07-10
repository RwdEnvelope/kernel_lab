#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;
    
    printf("Parent process: PID=%d\n", getpid());
    
    // 创建第一个子进程
    pid1 = fork();
    if (pid1 == 0) {
        printf("Child 1: PID=%d, PPID=%d\n", getpid(), getppid());
        sleep(60);  // 保持运行60秒
        exit(0);
    }
    
    // 创建第二个子进程
    pid2 = fork();
    if (pid2 == 0) {
        printf("Child 2: PID=%d, PPID=%d\n", getpid(), getppid());
        sleep(60);  // 保持运行60秒
        exit(0);
    }
    
    printf("Parent waiting... Press Ctrl+C to exit\n");
    printf("Child 1 PID: %d\n", pid1);
    printf("Child 2 PID: %d\n", pid2);
    
    // 等待子进程
    wait(NULL);
    wait(NULL);
    
    return 0;
}
