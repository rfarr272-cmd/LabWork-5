#include "Task.h"

#include <fstream>
#include <iostream>

bool Task::BumpTextByOne(const std::string& src, const std::string& dst) {
    std::ifstream fin(src);
    std::ofstream fout(dst, std::ios::trunc);
    if (!fin.is_open() || !fout.is_open()) {
        std::cout << "Не открыть файлы" << std::endl;
        return false;
    }
    int v = 0;
    std::cout << "\nБыло -> Стало:" << std::endl;
    while (fin >> v) {
        fout << (v + 1) << std::endl;
        std::cout << v << " -> " << (v + 1) << std::endl;
    }
    fin.close();
    fout.close();
    return true;
}

void Task::Task4Run(const std::string& src, const std::string& dst) {
    if (src.empty() || dst.empty()) {
        std::cout << "Пути не могут быть пустыми!" << std::endl;
        return;
    }
    BumpTextByOne(src, dst);
}