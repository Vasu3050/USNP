#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int i;
    pid_t pid;

    setbuf(stdout, NULL);   

    pid = fork();
    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }

    if (pid == 0) {
        for (i = 1; i <= 5; i++) {
            printf("Child Process: %d\n", i);
            sleep(1);
        }
    } else {
        for (i = 1; i <= 5; i++) {
            printf("Parent Process: %d\n", i);
            sleep(1);
        }
        wait(NULL);
    }
    return 0;
}
