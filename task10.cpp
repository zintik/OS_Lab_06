#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <sys/inotify.h>
#include <unistd.h>

using namespace std;

void countLines(string path, int& count) {
    ifstream file(path);
    string line;

    while (getline(file, line))
        count++;
}

void countSentences(string path, int& count) {
    ifstream file(path);
    char c;

    while (file.get(c)) {
        if (c == '.' || c == '!' || c == '?')
            count++;
    }
}

int main() {
    int fd = inotify_init();

    if (fd < 0) {
        perror("inotify_init");
        return 1;
    }

    int wd = inotify_add_watch(
        fd, "watch_dir", IN_CLOSE_WRITE
    );

    if (wd < 0) {
        perror("inotify_add_watch");
        close(fd);
        return 1;
    }

    cout << "Очікування нових файлів..." << endl;

    alignas(inotify_event) char buffer[4096];

    while (true) {
        ssize_t length = read(fd, buffer, sizeof(buffer));

        if (length <= 0)
            break;

        for (ssize_t i = 0; i < length;) {
            auto* event =
                reinterpret_cast<inotify_event*>(buffer + i);

            if (event->len && !(event->mask & IN_ISDIR)) {
                string path = string("watch_dir/") + event->name;

                int lines = 0;
                int sentences = 0;

                thread t1(countLines, path, ref(lines));
                thread t2(countSentences, path, ref(sentences));

                t1.join();
                t2.join();

                cout << "Файл: " << event->name << endl;
                cout << "Кількість рядків: " << lines << endl;
                cout << "Кількість речень: " << sentences << endl;
            }

            i += sizeof(inotify_event) + event->len;
        }
    }

    close(fd);
    return 0;
}
