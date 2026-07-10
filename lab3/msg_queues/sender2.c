#include "fuc.h"

int run_sender2()
{
    int msgid;
    message msg;
    int ret;


    sem_t *reply_over32; 
    reply_over32 = sem_open("reply_over32", O_RDWR);


    msgid = msgget((key_t)KEY, 0666);
    if (msgid == -1)
    {
        perror("msgget failed");
        return 1;
    }

    printf("Sender2 已启动，请输入消息（输入 exit 结束）:\n");

    while (1)
    {
        printf("> ");
        if (scanf("%s", msg.text) != 1) break;

        msg.type = 2;

        if (strncmp(msg.text, "end2", 4) == 0)
        {
            ret = my_msgsnd(msgid, &msg, "sender2");
            sem_wait(reply_over32); 
            msgrcv(msgid, &msg, MAX_TEXT_SIZE, 32, 0);
            printf("sender2 收到回复: %s\n", msg.text);
            break;
        }
        ret = my_msgsnd(msgid, &msg, "sender2");
        if (ret == -1) break;
    }

    return 0;
}

int main()
{
    return run_sender2();
}
