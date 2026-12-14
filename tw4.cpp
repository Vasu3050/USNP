#include <iostream>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
using namespace std;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        cout << "Usage: " << argv[0] << " filename\n";
        return 1;
    }

    int fd = open(argv[1], O_RDWR);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    
    struct flock lock;
    lock.l_type   = F_WRLCK;
    lock.l_whence = SEEK_END;
    lock.l_start  = -100;
    lock.l_len    = 100;
    lock.l_pid    = getpid();

    if (fcntl(fd, F_SETLK, &lock) == -1) {
        cout << "Process " << getpid() << " could not acquire the lock.\n";
        if (fcntl(fd, F_GETLK, &lock) != -1 && lock.l_type != F_UNLCK) {
            cout << "File is locked by process PID: " << lock.l_pid << endl;
        }
    } else {
        cout << "Process " << getpid() << " acquired the lock.\n";

        if (lseek(fd, -50, SEEK_END) == -1) {
            perror("lseek");
        } else {
            char ch;
            cout << "Last 50 bytes of file:\n";
            while (read(fd, &ch, 1) > 0)
                cout << ch;
            cout << "\n";
        }

        sleep(5);

        lock.l_type = F_UNLCK;
        if (fcntl(fd, F_SETLK, &lock) == -1)
            perror("unlock");
        else
            cout << "Process " << getpid() << " released the lock.\n";
    }

    if (pid > 0)
        wait(NULL);      

    close(fd);
    return 0;
}
