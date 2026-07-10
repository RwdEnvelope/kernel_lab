#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#include<sys/wait.h>

char *sys_cmd [4] = {"exit", "cmd1", "cmd2", "cmd3"};

int get_cmd_id(char *cmd){
    int i;
    for(i = 0; i < 4; i++){
        if(strcmp(cmd, sys_cmd[i]) == 0){
            return i;
        }
    }
    return -1;
}

int parse_cmd(char *input, char **args, int max_args) {
    int count = 0;
    char *token;
    input[strcspn(input, "\n")] = 0;
    
    token = strtok(input, " \t");
    while(token != NULL && count < max_args - 1) {
        args[count++] = token;
        token = strtok(NULL, " \t");
    }
    args[count] = NULL;
    return count;
}

void z_fork(char **args, int cmd_id){
    pid_t pid = fork();
    if(pid < 0){
        printf("fork error\n");
        exit(1); 
    } else if(pid == 0){
        switch (cmd_id) {
        case 1:
            execv("./cmd1", args);            
            break;
        case 2:
            execv("./cmd2", args);           
            break;
        case 3:
            execv("./cmd3", args);          
            break;
        }
        printf("exec error: %s\n", args[0]);
        exit(1);
    }
}

int main(){
    char input[256];          
    char *args[20];           
    int cmd_id = -1;
    printf("====================================\n");
    printf("   欢迎使用简易Shell (myshell)\n");
    printf("   输入 'exit' 退出shell\n");
    printf("   可用命令: cmd1, cmd2, cmd3\n");
    printf("====================================\n\n");
    
    while(1){
        printf("command> ");
        fflush(stdout);        
        

        if(fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        int arg_count = parse_cmd(input, args, 20);
        if(arg_count == 0) {
            continue; 
        }
        
        cmd_id = get_cmd_id(args[0]);
        
        if(cmd_id == -1){
            printf("command not found: %s\n", args[0]);
        } else if(cmd_id == 0){
            printf("Goodbye!\n");
            exit(0);
        } else {
            z_fork(args, cmd_id);
            wait(NULL);
        }
    }
    return 0;
}
