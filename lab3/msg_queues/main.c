#include "fuc.h"


void *run_receiver1(void *arg)
{
    int close1 = 0;
    int close2 = 0;
    message msg;
    int msgid;

    sem_t *reply_over31;
    sem_t *reply_over32;
    sem_t *mutex;

    mutex = sem_open("/mutex", O_CREAT | O_RDWR, 0666, 1);
    reply_over31 = sem_open("reply_over31", O_CREAT | O_RDWR, 0666, 0);
    reply_over32 = sem_open("reply_over32", O_CREAT | O_RDWR, 0666, 0);

    msgid = msgget((key_t)KEY, 0666 | IPC_CREAT);
    if (msgid == -1) {
        printf("msgget failed!\n");
        return NULL;
    }

    printf("=== 接收器线程 启动 ===\n");
    while (1) {
        if (close1 == 0) {
            sem_wait(mutex);
            if (msgrcv(msgid, &msg, MAX_TEXT_SIZE, 1, IPC_NOWAIT) != -1) {
                printf("Receiver1 收到 sender1：%s\n", msg.text);
                if (strcmp(msg.text, "end1") == 0) {
                    close1 = 1;
                    strcpy(msg.text, "over1");
                    msg.type = 31;
                    my_msgsnd(msgid, &msg, "receiver1");
                    sem_post(reply_over31);
                }
            }
            sem_post(mutex);
        }

        if (close2 == 0) {
            sem_wait(mutex);
            if (msgrcv(msgid, &msg, MAX_TEXT_SIZE, 2, IPC_NOWAIT) != -1) {
                printf("Receiver1 收到 sender2：%s\n", msg.text);
                if (strcmp(msg.text, "end2") == 0) {
                    close2 = 1;
                    strcpy(msg.text, "over2");
                    msg.type = 32;
                    my_msgsnd(msgid, &msg, "receiver1");
                    sem_post(reply_over32);
                }
            }
            sem_post(mutex);
        }

        if (close1 && close2) {
            printf("=== 所有通信结束 ===\n");
            break;
        }
        sleep(1);
    }

    sem_close(mutex);
    sem_close(reply_over31);
    sem_close(reply_over32);
    return NULL;
}

void *run_sender1(void *arg)
{
    int msgid;
    message msg;
    int ret;

    sem_t *reply_over31 = sem_open("reply_over31", O_RDWR);
    msgid = msgget((key_t)KEY, 0666);

    printf("=== Sender1 线程 启动 ===\n");
    while (1) {
        printf("> ");
        if (scanf("%s", msg.text) != 1) break;

        msg.type = 1;
        if (strncmp(msg.text, "end1", 4) == 0) {
            my_msgsnd(msgid, &msg, "sender1");
            sem_wait(reply_over31);
            msgrcv(msgid, &msg, MAX_TEXT_SIZE, 31, 0);
            printf("sender1 收到回复：%s\n", msg.text);
            break;
        }
        my_msgsnd(msgid, &msg, "sender1");
    }
    return NULL;
}

void *run_sender2(void *arg)
{
    int msgid;
    message msg;
    int ret;

    sem_t *reply_over32 = sem_open("reply_over32", O_RDWR);
    msgid = msgget((key_t)KEY, 0666);

    printf("=== Sender2 线程 启动 ===\n");
    while (1) {
        printf("> ");
        if (scanf("%s", msg.text) != 1) break;

        msg.type = 2;
        if (strncmp(msg.text, "end2", 4) == 0) {
            my_msgsnd(msgid, &msg, "sender2");
            sem_wait(reply_over32);
            msgrcv(msgid, &msg, MAX_TEXT_SIZE, 32, 0);
            printf("sender2 收到回复：%s\n", msg.text);
            break;
        }
        my_msgsnd(msgid, &msg, "sender2");
    }
    return NULL;
}


int main()
{
    pthread_t receiver, sender1, sender2;

    thread_create(&receiver, NULL, run_receiver1, NULL);
    sleep(1);
    pthread_create(&sender1, NULL, run_sender1, NULL);
    pthread_create(&sender2, NULL, run_sender2, NULL)p;


    pthread_join(receiver, NULL);
    pthread_join(sender1, NULL);
    pthread_join(sender2, NULL);


    sem_unlink("/mutex");
    sem_unlink("reply_over31");
    sem_unlink("reply_over32");


    int msgid = msgget(KEY, 0666);
    msgctl(msgid, IPC_RMID, NULL);

    printf("程序安全退出\n");
    return 0;
}
