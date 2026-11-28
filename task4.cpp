#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main() {
    cout << "Батьківський процес почав роботу" << endl;

    pid_t pid = fork();

    if (pid < 0) {
        cerr << "Помилка створення процесу" << endl;
        return 1;
    }

    if (pid == 0) {
        cout << "Дочірній процес почав роботу" << endl;
        sleep(2);

        cout << "Дочірній процес виконується" << endl;
        sleep(2);

        cout << "Дочірній процес завершив роботу" << endl;
    } else {
        wait(nullptr);
        cout << "Батьківський процес: дочірній процес завершився" << endl;
    }

    return 0;
}
