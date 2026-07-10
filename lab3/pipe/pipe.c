#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#define SEM_W "sem_write"
#define SEM_R "sem_read"
#define ENABLE_NUM  3

void write_to_pipe(int fd[2], int sid);
int read_from_pipe(int fd[2]);
void P(sem_t *sem_ptr);
void V(sem_t *sem_ptr);
void catch_INT(int sig);
void destroy_sem();

int main(void){
    int fd[2];
    pid_t pid;
    int sid = 0, i;
    sem_t *write_psx, *read_psx;

    write_psx = sem_open(SEM_W, O_CREAT, 0666, 1);
    read_psx  = sem_open(SEM_R, O_CREAT, 0666, 0);

    if(pipe(fd) < 0){
        printf("pipe error\n");
        exit(1);
    }

    for(i=0; i<ENABLE_NUM; i++){
        pid = fork();
        sid++;
        if(pid < 0){
            printf("fork error\n");
            destroy_sem();
            exit(0);
        }else if(pid == 0){
            break;
        }
    }

    if(pid == 0){ 
        P(write_psx);
        write_to_pipe(fd, sid);
        V(write_psx);

        V(read_psx);
        exit(0);
    }else{ 
        signal(SIGINT, catch_INT);
        for(i=0; i<ENABLE_NUM; i++){
            P(read_psx);
        }
        close(fd[1]);
        read_from_pipe(fd);
        for(i=0; i<ENABLE_NUM; i++){
            wait(NULL);
        }

        destroy_sem();
    }
    return 0;
}

void write_to_pipe(int fd[2], int sid){
    char buf[100];
    close(fd[0]);
    memset(buf, sid + '0', 100);
    printf("child proc %d write 100 bytes data\n", sid);
    write(fd[1], buf, sizeof(buf));
}

int read_from_pipe(int fd[2]){
    int ret;
    char buf[1024];
    memset(buf, 0, sizeof(buf));

    printf("\nfather start to read ALL data:\n");
    while((ret = read(fd[0], buf, 1024)) > 0){
        printf("father read %d bytes\n", ret);
    }
    return 0;
}

void P(sem_t *sem_ptr){ sem_wait(sem_ptr); }
void V(sem_t *sem_ptr){ sem_post(sem_ptr); }

void catch_INT(int sig){
    printf("\ncatch ctrl+c, exit\n");
    destroy_sem();
    exit(0);
}

void destroy_sem(){
    sem_unlink(SEM_W);
    sem_unlink(SEM_R);
}
