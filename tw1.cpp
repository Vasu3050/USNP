#include <iostream>
#include <cstdlib>
using namespace std;

int main() {
    cout << "=== UNIX Environment Information ===" << endl;

    cout << "\n1. Operating System Information:" << endl;
    system("uname -a");

    cout << "\n2. Current User:" << endl;
    system("whoami");

    cout << "\n3. Current Working Directory:" << endl;
    system("pwd");

    cout << "\n4. Current Date and Time:" << endl;
    system("date");

    cout << "\n5. Logged-in Users:" << endl;
    system("who");

    cout << "\n6. CPU Information:" << endl;
    system("lscpu | head -10");

    cout << "\n7. Memory Information:" << endl;
    system("free -h");

    cout << "\n8. Disk Usage:" << endl;
    system("df -h");

    cout << "\n9. Files in Current Directory:" << endl;
    system("ls -l");

    cout << "\n10. PATH Environment Variable:" << endl;
    system("echo $PATH");

    return 0;
}
