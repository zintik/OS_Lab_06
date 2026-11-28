#include <iostream>
#include <unistd.h>

using namespace std;

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Помилка створення процесу" << endl;
        return 1;
    }

    if (pid == 0) {
        cout << "Дочірній процес. PID: "
             << getpid() << endl;
    } else {
        cout << "Батьківський процес. PID: "
             << getpid() << endl;
    }

    return 0;
}
