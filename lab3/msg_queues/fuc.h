#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/msg.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/sem.h>
#include <pthread.h>
 
#define MAX_TEXT_SIZE 512
#define KEY 1100
 
typedef struct my_msg_buffer
{
    long int type;
    char text[MAX_TEXT_SIZE];
} message;
 
int my_msgsnd(int msgid, message *msg, char *location)
{
    printf("--------------------------------------------\n");
    printf("in my_msgsnd,location is %s\n", location);
    printf("message is %s\n\n", msg->text);
    if (msgsnd(msgid, (void *)msg, MAX_TEXT_SIZE, 0) < 0)
    {
        printf("in %s,msgsnd failed!\n", location);
        return -1;
    }
    return 0;
}