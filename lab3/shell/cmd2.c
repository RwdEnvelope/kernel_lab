#include <stdio.h>
#include <time.h>

int main() {
    time_t now;
    struct tm *local;
    
    printf("===== cmd1 程序执行 =====\n");
    time(&now);
    local = localtime(&now);
    printf("当前日期和时间: %s", asctime(local));
    printf("进程ID: %d\n", getpid());
    printf("========================\n");
    
    return 0;
}
