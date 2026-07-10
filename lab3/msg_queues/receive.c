#include "fuc.h"
 
int run_receiver1()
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

    if (msgid == -1)
    {
        printf("msgget failed!\n");
        return 1;
    }
 
    printf("in function receiver1()\n");
    while (1)
    {
        if (close1 == 0)
        {
            sem_wait(mutex);
            if (msgrcv(msgid, &msg, MAX_TEXT_SIZE, 1, IPC_NOWAIT) != -1)
            {
                printf("Receiver1 收到 sender1 消息: %s\n", msg.text);

                if (strcmp(msg.text, "end1") == 0)
                {
                    close1 = 1;
                    strcpy(msg.text, "over1");
                    msg.type = 31;
                    my_msgsnd(msgid, &msg, "receiver1 -> sender1");
                    sem_post(reply_over31);
                }
            }
            sem_post(mutex);
        }

        if (close2 == 0)
        {
            sem_wait(mutex);
            if (msgrcv(msgid, &msg, MAX_TEXT_SIZE, 2, IPC_NOWAIT) != -1)
            {
                printf("Receiver1 收到 sender2 消息: %s\n", msg.text);
                if (strcmp(msg.text, "end2") == 0)
                {
                    close2 = 1;
                    strcpy(msg.text, "over2");
                    msg.type = 32;
                    my_msgsnd(msgid, &msg, "receiver1 -> sender2");
                    sem_post(reply_over32);
                }
            }
            sem_post(mutex);
        }

        if (close1 == 1 && close2 == 1)
        {
            printf("all roads closed, over!\n");
            break;
        }

        sleep(1);
    }

    // msgctl(msgid, IPC_RMID, NULL);

    sem_close(mutex);
    sem_close(reply_over31);
    sem_close(reply_over32);

    sem_unlink("/mutex");
    sem_unlink("reply_over31");
    sem_unlink("reply_over32");

    return 0;
}
 
int main()
{
    run_receiver1();
    return 0;
}
