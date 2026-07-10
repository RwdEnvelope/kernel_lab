#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 1024
#define KEY_NUM 1111

void P(sem_t *semp) {
    if (sem_wait(semp) == -1) {
        perror("sem_wait error");
        exit(1);
    }
}

void V(sem_t *semp) {
    if (sem_post(semp) == -1) {
        perror("sem_post error");
        exit(1);
    }
}

key_t key;
int shmid;
void *shmp;
sem_t *send_psx;
sem_t *recv_psx;
sem_t *final_psx;

void init();
void close_all();
void catch_INT(int sig);

int main(void) {
    char input[SHM_SIZE];
    signal(SIGINT, catch_INT);

    init();
    printf("receiver启动，等待sender消息...\n");

    P(recv_psx);

    P(send_psx);
    strcpy(input, (char *)shmp);
    memset(shmp, 0, SHM_SIZE);
    V(send_psx);

    printf("receiver收到消息: %s\n", input);

    P(send_psx);
    strcpy((char *)shmp, "over");
    V(send_psx);
    V(final_psx);

    close_all();
    printf("receiver结束运行\n");
    return 0;
}

void init() {
    key = KEY_NUM;

    int retry = 3;
    while (retry--) {
        shmid = shmget(key, SHM_SIZE, 0666);
        if (shmid != -1) break;
        sleep(1);
    }
    if (shmid < 0) {
        perror("shmget error: 请先启动sender");
        close_all();
        exit(1);
    }

    shmp = shmat(shmid, NULL, 0);
    if (shmp == (void *)-1) {
        perror("shmat error");
        close_all();
        exit(1);
    }

    send_psx = sem_open("sem_send", 0);
    recv_psx = sem_open("sem_recv", 0);
    final_psx = sem_open("sem_fin", 0);

    if (send_psx == SEM_FAILED || recv_psx == SEM_FAILED || final_psx == SEM_FAILED) {
        perror("sem_open error");
        close_all();
        exit(1);
    }
}

void close_all() {
    if (send_psx != SEM_FAILED) sem_close(send_psx);
    if (recv_psx != SEM_FAILED) sem_close(recv_psx);
    if (final_psx != SEM_FAILED) sem_close(final_psx);
    if (shmp != NULL && shmp != (void *)-1) {
        shmdt(shmp);
    }
}

void catch_INT(int sig) {
    printf("\n收到中断信号，receiver安全退出\n");
    close_all();
    exit(0);
}
