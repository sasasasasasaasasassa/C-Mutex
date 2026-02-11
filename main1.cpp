#include <iostream>
#include <mutex>
#include <fstream>
#include <string>
#include <thread>
using namespace std;
mutex m;
void Producer() {
    m.lock();
    ofstream file("string.txt", ios::trunc);
    for (int i = 0; i < 100; i++) {
        cout << "Enter string: ";
        string str;
        cin >> str;
        file << str << "\n";
    }
    file.close();
    m.unlock();
}

void Consumer() {
    m.lock();
    ifstream ifF("string.txt");
    string buffFile;
    while (!ifF.eof()) {
        getline(ifF, buffFile);
        cout << buffFile << "\n";
    }
    ifF.close();
    m.unlock();
}

int main() {
    thread t1(Producer);
    thread t2(Consumer);

    t1.join();
    t2.join();
}