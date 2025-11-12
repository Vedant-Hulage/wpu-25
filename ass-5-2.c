                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#define MAX 20

int main() {
    int fd1[2], fd2[2], n;
    char pmsg[MAX], cmsg[MAX];
    pid_t pid;

    pipe(fd1);
    pipe(fd2);

     if ((pid = fork()) < 0)
  {
    printf("Fork error!!!");
    exit(1);
  }

    if(pid > 0) {
        close(fd1[0]);
        close(fd2[1]);

    printf("Enter the string to give to the child: ");
    fgets(pmsg, MAX, stdin);
        write(fd1[1], pmsg, MAX);
 
        n = read(fd2[0], cmsg, MAX);
        cmsg[n] = '\0';
        printf("\nData read by parent from child: %s\n", cmsg);

        close(fd1[1]);
        close(fd2[0]);
    } else {
        close(fd1[1]);
        close(fd2[0]);

        n = read(fd1[0], cmsg, MAX);
        cmsg[n] = '\0';
        printf("\nData read by child from parent: %s\n", cmsg);
        printf("Enter the string to send back to parent: ");
        fgets(pmsg, MAX, stdin);

        write(fd2[1], pmsg, MAX);

        close(fd1[0]);
        close(fd2[1]);
    }
    exit(0);
}

