#include "Task.h"

#include <fstream>
#include <iostream>
#include <limits>

bool Task::SumFirstAndMin(const std::string& path, int& head, int& low) {
    std::ifstream fin(path);
    if (!fin.is_open()) {
        std::cout << "Не открыть файл!" << std::endl;
        return false;
    }
    std::cout << "\nСодержимое файла:" << std::endl;
    std::string line;
    while (std::getline(fin, line)) {
        std::cout << line << std::endl;
    }
    fin.clear();
    fin.seekg(0);
    int v = 0;
    bool first = true;
    low = std::numeric_limits<int>::max();
    while (fin >> v) {
        if (first) {
            head = v;
            first = false;
        }
        if (v < low) {
            low = v;
        }
    }
    fin.close();
    if (first) {
        std::cout << "Файл пуст!" << std::endl;
        return false;
    }
    return true;
}

void Task::Task5Run(const std::string& path) {
    if (path.empty()) {
        std::cout << "Путь не может быть пустым!" << std::endl;
        return;
    }
    int head = 0;
    int low = 0;
    if (!SumFirstAndMin(path, head, low)) {
        return;
    }
    std::cout << "\nПервый: " << head << std::endl;
    std::cout << "Минимальный: " << low << std::endl;
    std::cout << "Сумма: " << head + low << std::endl;
}