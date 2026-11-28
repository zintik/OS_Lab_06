#include <iostream>
#include <pthread.h>

using namespace std;

void* thread1(void* arg) {
    cout << "Перший потік виконується" << endl;
    return nullptr;
}

void* thread2(void* arg) {
    cout << "Другий потік виконується" << endl;
    return nullptr;
}

int main() {
    pthread_t t1, t2;

    pthread_create(&t1, nullptr, thread1, nullptr);
    pthread_create(&t2, nullptr, thread2, nullptr);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    cout << "Обидва потоки завершено" << endl;

    return 0;
}
