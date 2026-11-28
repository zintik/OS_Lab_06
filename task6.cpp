#include <iostream>
#include <pthread.h>

using namespace std;

struct Numbers {
    int a;
    int b;
};

void* sum(void* arg) {
    Numbers* n = static_cast<Numbers*>(arg);
    cout << "Сума: " << n->a + n->b << endl;
    return nullptr;
}

void* product(void* arg) {
    Numbers* n = static_cast<Numbers*>(arg);
    cout << "Добуток: " << n->a * n->b << endl;
    return nullptr;
}

int main() {
    pthread_t t1, t2;
    Numbers n = {5, 10};

    pthread_create(&t1, nullptr, sum, &n);
    pthread_create(&t2, nullptr, product, &n);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    return 0;
}
