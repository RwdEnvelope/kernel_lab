CC = gcc
CFLAGS = -Wall -g

all: cmd1 cmd2 cmd3 myshell

cmd1: cmd1.c
	$(CC) $(CFLAGS) -o cmd1 cmd1.c

cmd2: cmd2.c
	$(CC) $(CFLAGS) -o cmd2 cmd2.c

cmd3: cmd3.c
	$(CC) $(CFLAGS) -o cmd3 cmd3.c

myshell: myshell.c
	$(CC) $(CFLAGS) -o myshell myshell.c

clean:
	rm -f cmd1 cmd2 cmd3 myshell

.PHONY: all clean
