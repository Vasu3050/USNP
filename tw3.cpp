#include <iostream>
#include <cstring>
#include <cstdio>
#include <sys/types.h>
#include <unistd.h>
using namespace std;

int main(int argc, char *argv[]) {
    
    
    if ((argc < 3 || argc > 4) || (argc == 4 && strcmp(argv[1], "-s") != 0)) {
        cerr << "Usage: " << argv[0] << " [-s] <orig_file> <new_file>\n";
        return 1;
    }

    if (argc == 4) {
        if (symlink(argv[2], argv[3]) == -1) {
            perror("symlink");
            return 1;
        }
        cout << "Symbolic link of file created successfully\n";
    } else {
        if (link(argv[1], argv[2]) == -1) {
            perror("link");
            return 1;
        }
        cout << "Hard link of file created successfully\n";
    }
    return 0;
}
