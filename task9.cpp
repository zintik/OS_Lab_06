#include <iostream>
#include <pthread.h>

using namespace std;

void* calculate(void* arg) {
    int* sum = static_cast<int*>(arg);

    for (int i = 1; i <= 100; i++) {
        *sum += i;
    }

    return nullptr;
}

int main() {
    pthread_t thread;
    int sum = 0;

    pthread_create(&thread, nullptr, calculate, &sum);
    pthread_join(thread, nullptr);

    cout << "Сума перших 100 натуральних чисел: "
         << sum << endl;

    return 0;
}
