#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

mutex mtx;
condition_variable cv;
bool ready = false;






// Поток, который читает из файла
void waitingThread() {
    unique_lock<mutex> lock(mtx);
    cout << "Ожидающий поток: жду сигнал..." << endl;

    // Ждём пока ready не станет true
    while (!ready) {
        cv.wait(lock);
    }

    cout << "Ожидающий поток: сигнал получен! Читаю файл..." << endl;
    lock.unlock();

    // Читаем файл
    ifstream file("data.txt");
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}






// Поток, который пишет в файл
void signalingThread() {
    Sleep(1000);

    {
        lock_guard<mutex> lk(mtx);
        ofstream file("data.txt");
        for (int i = 1; i <= 10; i++) {
            file << "Строка " << i << endl;
        }
        file.close();

        ready = true;
        cout << "Сигналящий поток: файл записан" << endl;
    }

    cv.notify_one();
}





int main() {
    setlocale(0, "ru");

    thread t1(waitingThread);
    thread t2(signalingThread);

    t1.join();
    t2.join();
    cout << "Готово." << endl;
    return 0;
}