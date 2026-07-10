#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    printf("===== cmd2 程序执行 =====\n");
    printf("系统信息:\n");
    printf("主机名: ");
    system("hostname");
    printf("当前用户: ");
    system("whoami");
    printf("进程ID: %d\n", getpid());
    printf("========================\n");
    
    return 0;
}
