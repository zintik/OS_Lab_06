#include <iostream>
#include <pthread.h>

using namespace std;

struct Numbers {
    int a;
    int b;
};

void* sum(void* arg) {
    Numbers* n = static_cast<Numbers*>(arg);
    int* result = new int(n->a + n->b);
    pthread_exit(result);
}

void* product(void* arg) {
    Numbers* n = static_cast<Numbers*>(arg);
    int* result = new int(n->a * n->b);
    pthread_exit(result);
}

int main() {
    pthread_t t1, t2;
    Numbers n = {5, 10};

    void* r1;
    void* r2;

    pthread_create(&t1, nullptr, sum, &n);
    pthread_create(&t2, nullptr, product, &n);

    pthread_join(t1, &r1);
    pthread_join(t2, &r2);

    int s = *static_cast<int*>(r1);
    int p = *static_cast<int*>(r2);

    cout << "Сума: " << s << endl;
    cout << "Добуток: " << p << endl;

    if (s > p)
        cout << "Сума більша за добуток" << endl;
    else if (s < p)
        cout << "Добуток більший за суму" << endl;
    else
        cout << "Результати рівні" << endl;

    delete static_cast<int*>(r1);
    delete static_cast<int*>(r2);

    return 0;
}
