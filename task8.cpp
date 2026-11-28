#include <iostream>
#include <pthread.h>

using namespace std;

void* worker(void* arg) {
    pthread_t* id = static_cast<pthread_t*>(arg);
    *id = pthread_self();
    return nullptr;
}

int main() {
    pthread_t t1, t2;
    pthread_t id1, id2;

    pthread_create(&t1, nullptr, worker, &id1);
    pthread_create(&t2, nullptr, worker, &id2);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);

    cout << "Ідентифікатор першого потоку: " << id1 << endl;
    cout << "Ідентифікатор другого потоку: " << id2 << endl;

    if (pthread_equal(id1, id2))
        cout << "Ідентифікатори однакові" << endl;
    else
        cout << "Ідентифікатори різні" << endl;

    return 0;
}
