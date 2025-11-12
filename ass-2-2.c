#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    pid_t child_pid = fork();

    if (child_pid > 0) {

        printf("Parent process (PID: %d) sleeping for 10 seconds...\n", getpid());
        sleep(10);
        printf("Process table snapshot:\n");
        system("ps -axj | tail");
        sleep(5);
        printf("Parent process exiting.\n");
    } 
    else if (child_pid == 0) {
    
        printf("Child process (PID: %d) exiting now...\n", getpid());
        exit(0);
    } 
    else {
        perror("fork failed");
        return 1;
    }
    return 0;
}
