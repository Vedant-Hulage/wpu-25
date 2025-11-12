#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    int pid = fork();
    if (pid) {
        printf("\nParent process running.........\n");
        printf("parent process id %d\n", getpid());
        printf("child process id %d\n", pid);
    } 
    else {
        sleep(10);
        printf("\nChild process running.........\n");
        printf("child process id %d\n", getpid());
        printf("parent process id %d\n", getppid());
    }
    return 0;
}
