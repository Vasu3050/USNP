#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <sys/resource.h>
#include <setjmp.h>
using namespace std;

extern char **environ;
jmp_buf buffer;

void jump_demo() {
    cout << "\n--- NON-LOCAL JUMPS ---\n";
    int n = setjmp(buffer);
    if (n == 0) {
        cout << "First execution of setjmp(), returned 0\n";
        longjmp(buffer, 1);
    } else {
        cout << "Returned using longjmp(): " << n << endl;
    }
}

void resource_demo() {
    struct rlimit r;
    cout << "\n--- RESOURCE LIMITS ---\n";
    if (getrlimit(RLIMIT_NOFILE, &r) == 0) {
        cout << "Soft Limit: " << r.rlim_cur << endl;
        cout << "Hard Limit: " << r.rlim_max << endl;

        if (r.rlim_cur > 50) {
            r.rlim_cur = 50;              
            if (setrlimit(RLIMIT_NOFILE, &r) == -1)
                perror("setrlimit");
        }

        getrlimit(RLIMIT_NOFILE, &r);
        cout << "Updated Soft Limit: " << r.rlim_cur << endl;
    } else {
        perror("getrlimit");
    }
}

void environment_demo(char *envp[]) {
    cout << "\n--- USING envp ---\n";
    for (int i = 0; envp[i] != NULL; i++)
        cout << envp[i] << endl;

    cout << "\n--- USING environ ---\n";
    for (int i = 0; environ[i] != NULL; i++)
        cout << environ[i] << endl;

    cout << "\n--- USING getenv() ---\n";
    cout << "HOME: " << (getenv("HOME") ? getenv("HOME") : "Not set") << endl;
    cout << "USER: " << (getenv("USER") ? getenv("USER") : "Not set") << endl;
    cout << "PATH: " << (getenv("PATH") ? getenv("PATH") : "Not set") << endl;
}

int main(int argc, char *argv[], char *envp[]) {
    cout << "UNIX SYSTEM PROGRAMMING\n";
    resource_demo();
    jump_demo();
    environment_demo(envp);
    return 0;
}
