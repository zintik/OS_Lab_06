#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

extern char** environ;

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Помилка створення процесу" << endl;
        return 1;
    }

    if (pid == 0) {
        cout << "Дочірній процес запускає ls" << endl;

        char name[] = "ls";
        char option[] = "-l";
        char* args[] = {name, option, nullptr};

        execve("/bin/ls", args, environ);

        perror("execve");
        return 1;
    } else {
        wait(nullptr);
        cout << "Батьківський процес завершено" << endl;
    }

    return 0;
}
