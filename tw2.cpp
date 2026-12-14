#include <iostream>
#include <unistd.h>
#include <limits.h>
using namespace std;

int main() {
    cout << "POSIX Configuration Limits" << endl;

    cout << "\n--- Compile-Time Configuration Limits ---" << endl;
#ifdef _POSIX_ARG_MAX
    cout << "_POSIX_ARG_MAX   : " << _POSIX_ARG_MAX
         << " bytes (Maximum size of arguments)" << endl;
#endif
#ifdef _POSIX_PATH_MAX
    cout << "_POSIX_PATH_MAX  : " << _POSIX_PATH_MAX
         << " bytes (Maximum pathname length)" << endl;
#endif
#ifdef _POSIX_NAME_MAX
    cout << "_POSIX_NAME_MAX  : " << _POSIX_NAME_MAX
         << " bytes (Maximum filename length)" << endl;
#endif
#ifdef _POSIX_OPEN_MAX
    cout << "_POSIX_OPEN_MAX  : " << _POSIX_OPEN_MAX
         << " (Maximum open file descriptors)" << endl;
#endif
#ifdef _POSIX_PIPE_BUF
    cout << "_POSIX_PIPE_BUF  : " << _POSIX_PIPE_BUF
         << " bytes (Atomic pipe write size)" << endl;
#endif
#ifdef _POSIX_CHILD_MAX
    cout << "_POSIX_CHILD_MAX : " << _POSIX_CHILD_MAX
         << " (Maximum child processes per user)" << endl;
#endif

    cout << "\n--- Runtime Configuration Limits ---" << endl;
    long value;

    value = sysconf(_SC_ARG_MAX);
    if (value != -1) cout << "_SC_ARG_MAX   : " << value << " bytes" << endl;

    value = sysconf(_SC_OPEN_MAX);
    if (value != -1) cout << "_SC_OPEN_MAX  : " << value << endl;

    value = sysconf(_SC_CHILD_MAX);
    if (value != -1) cout << "_SC_CHILD_MAX : " << value << endl;

    value = sysconf(_SC_CLK_TCK);
    if (value != -1) cout << "_SC_CLK_TCK   : " << value << " ticks/second" << endl;

    value = pathconf("/", _PC_PATH_MAX);
    if (value != -1) cout << "_PC_PATH_MAX  : " << value << " characters" << endl;

    cout << "\n--- POSIX Version ---" << endl;
    value = sysconf(_SC_VERSION);
    if (value != -1) cout << "POSIX Version : " << value << endl;

    return 0;
}
