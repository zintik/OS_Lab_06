#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    std::cout << "Початок роботи" << std::endl;

    if (fork() == -1) {
        perror("fork");
        return 1;
    }

    sleep(30);
    return 0;
}
