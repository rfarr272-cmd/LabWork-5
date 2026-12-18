#include "Task.h"

#include <cctype>
#include <fstream>
#include <iostream>

int Task::FilterByLastChar(const std::string& src, const std::string& dst,
    char letter) {
    std::ifstream fin(src);
    std::ofstream fout(dst, std::ios::trunc);
    if (!fin.is_open() || !fout.is_open()) {
        std::cout << "Не открыть файлы!" << std::endl;
        return -1;
    }
    std::string line;
    int kept = 0;
    std::cout << "\nПодходящие строки (в " << dst << "):" << std::endl;
    while (std::getline(fin, line)) {
        if (!line.empty() &&
            std::tolower(static_cast<unsigned char>(line.back())) ==
            std::tolower(static_cast<unsigned char>(letter))) {
            fout << line << std::endl;
            std::cout << line << std::endl;
            ++kept;
        }
    }
    fin.close();
    fout.close();
    return kept;
}

void Task::Task6Run(const std::string& src, const std::string& dst,
    char letter) {
    if (src.empty() || dst.empty()) {
        std::cout << "Пути не могут быть пустыми!" << std::endl;
        return;
    }
    int kept = FilterByLastChar(src, dst, letter);
    if (kept == 0) {
        std::cout << "Подходящих строк нет" << std::endl;
    }
}