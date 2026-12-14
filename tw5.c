#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;

    printf("\n1. Current Process Information:\n");
    fflush(stdout);
    system("ps -f");

    pid = fork();
    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {
        printf("\n2. Child Process:\n");
        printf("Child PID: %d\n", getpid());
        printf("Parent PID: %d\n", getppid());
        printf("Child process is terminating...\n");
        exit(0);
    } else {
        printf("\n3. Parent Process:\n");
        printf("Parent PID: %d\n", getpid());
        printf("Child PID: %d\n", pid);

        printf("\n4. Waiting 5 seconds...\n");
        fflush(stdout);
        sleep(5);

        printf("\n5. Checking Zombie Process...\n");
        printf("\n6. Zombie Process Status:\n");
        printf("Z indicates zombie process.\n");
        fflush(stdout);

        char command[100];
        sprintf(command, "ps -o pid,ppid,stat,cmd -p %d", pid);
        system(command);

        printf("\nParent sleeping for 10 seconds...\n");
        fflush(stdout);
        sleep(10);

        printf("\n7. Parent process terminating...\n");
    }
    return 0;
}
