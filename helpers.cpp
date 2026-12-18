#include "Task.h"

#include <cstdlib>
#include <fstream>
#include <iostream>

int Task::AskInt(const std::string& text, int lo, int hi) {
    int v = 0;
    while (true) {
        std::cout << text;
        if (std::cin >> v && std::cin.peek() == '\n' && v >= lo && v <= hi) {
            std::cin.ignore(10000, '\n');
            return v;
        }
        std::cout << "Неверно! Нужно целое от " << lo << " до " << hi
            << std::endl;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

double Task::AskDouble(const std::string& text, double lo, double hi) {
    double v = 0.0;
    while (true) {
        std::cout << text;
        if (std::cin >> v && std::cin.peek() == '\n' && v >= lo && v <= hi) {
            std::cin.ignore(10000, '\n');
            return v;
        }
        std::cout << "Неверно! Нужно число от " << lo << " до " << hi << "."
            << std::endl;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

std::string Task::AskExistingFile(const std::string& text) {
    std::string path;
    while (true) {
        std::cout << text;
        std::getline(std::cin, path);
        if (!path.empty()) {
            std::ifstream probe(path);
            if (probe.is_open()) {
                probe.close();
                return path;
            }
        }
        std::cout << "Файл не найден, попробуйте снова" << std::endl;
    }
}

bool Task::MakeBinary(const std::string& path, int amount, int lo, int hi) {
    std::ofstream fout(path, std::ios::binary | std::ios::trunc);
    if (!fout.is_open()) {
        std::cout << "Не открыть файл " << path << std::endl;
        return false;
    }
    for (int i = 0; i < amount; ++i) {
        int v = lo + std::rand() % (hi - lo + 1);
        fout.write(reinterpret_cast<const char*>(&v), sizeof(int));
    }
    fout.close();
    return true;
}

void Task::ShowBinary(const std::string& path) {
    std::ifstream fin(path, std::ios::binary);
    if (!fin.is_open()) {
        std::cout << "Не открыть файл " << path << std::endl;
        return;
    }
    int v = 0;
    std::cout << "\nСодержимое \"" << path << "\": ";
    while (fin.read(reinterpret_cast<char*>(&v), sizeof(int))) {
        std::cout << v << " ";
    }
    std::cout << std::endl;
    fin.close();
}

bool Task::MakeTextLines(const std::string& path, int amount, int lo,
    int hi) {
    std::ofstream fout(path, std::ios::trunc);
    if (!fout.is_open()) {
        std::cout << "Не открыть файл " << path << std::endl;
        return false;
    }
    for (int i = 0; i < amount; ++i) {
        int v = lo + std::rand() % (hi - lo + 1);
        fout << v << std::endl;
    }
    fout.close();
    return true;
}

bool Task::MakeTextGrid(const std::string& path, int rows, int cols, int lo,
    int hi) {
    std::ofstream fout(path, std::ios::trunc);
    if (!fout.is_open()) {
        std::cout << "Не открыть файл " << path << std::endl;
        return false;
    }
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            int v = lo + std::rand() % (hi - lo + 1);
            fout << v << " ";
        }
        fout << std::endl;
    }
    fout.close();
    return true;
}