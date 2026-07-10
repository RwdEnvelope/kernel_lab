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
void destroy();
void catch_INT(int sig);
void clean_residual();

int main(void) {
    char input[SHM_SIZE];
    char ack[SHM_SIZE];

    clean_residual();

    signal(SIGINT, catch_INT);

    init();
    memset(input, 0, sizeof(input));

    printf("请输入要发送的消息: ");
    scanf("%s", input);

    P(send_psx);
    memset(shmp, 0, SHM_SIZE);
    strcpy((char *)shmp, input);
    V(send_psx);

    V(recv_psx);

    P(final_psx);

    P(send_psx);
    strcpy(ack, (char *)shmp);
    V(send_psx);
    printf("sender收到应答: %s\n", ack);

    destroy();
    printf("sender结束运行\n");
    return 0;
}

void clean_residual() {
    sem_unlink("sem_send");
    sem_unlink("sem_recv");
    sem_unlink("sem_fin");

    key_t key = KEY_NUM;
    int shmid = shmget(key, SHM_SIZE, 0666);
    if (shmid != -1) {
        shmctl(shmid, IPC_RMID, NULL);
    }
}


void init() {
    key = KEY_NUM;

    shmid = shmget(key, SHM_SIZE, 0666 | IPC_CREAT);
    if (shmid < 0) {
        perror("shmget error");
        destroy();
        exit(1);
    }


    shmp = shmat(shmid, NULL, 0);
    if (shmp == (void *)-1) {
        perror("shmat error");
        destroy();
        exit(1);
    }

    send_psx = sem_open("sem_send", O_CREAT | O_EXCL, 0666, 1);
    recv_psx = sem_open("sem_recv", O_CREAT | O_EXCL, 0666, 0);
    final_psx = sem_open("sem_fin", O_CREAT | O_EXCL, 0666, 0);

    if (send_psx == SEM_FAILED || recv_psx == SEM_FAILED || final_psx == SEM_FAILED) {
        perror("sem_open error");
        destroy();
        exit(1);
    }
}

void destroy() {
    if (shmp != NULL && shmp != (void *)-1) {
        shmdt(shmp);
    }
    if (shmid > 0) {
        shmctl(shmid, IPC_RMID, NULL);
    }
    if (send_psx != SEM_FAILED) sem_close(send_psx);
    if (recv_psx != SEM_FAILED) sem_close(recv_psx);
    if (final_psx != SEM_FAILED) sem_close(final_psx);
    sem_unlink("sem_send");
    sem_unlink("sem_recv");
    sem_unlink("sem_fin");
}

void catch_INT(int sig) {
    printf("\n收到中断信号，sender安全退出\n");
    destroy();
    exit(0);
}
