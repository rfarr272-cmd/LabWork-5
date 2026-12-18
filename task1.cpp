#include "Task.h"

#include <fstream>
#include <iostream>

bool Task::BuildNeighborProducts(const std::string& src,
    const std::string& dst) {
    std::ifstream fin(src, std::ios::binary);
    std::ofstream fout(dst, std::ios::binary | std::ios::trunc);
    if (!fin.is_open() || !fout.is_open()) {
        std::cout << "Не открыть файлы!" << std::endl;
        return false;
    }
    int last = 0;
    int now = 0;
    bool has_last = false;
    int made = 0;
    while (fin.read(reinterpret_cast<char*>(&now), sizeof(int))) {
        if (has_last) {
            int prod = last * now;
            fout.write(reinterpret_cast<const char*>(&prod), sizeof(int));
            ++made;
        }
        last = now;
        has_last = true;
    }
    fin.close();
    fout.close();
    return made > 0;
}

void Task::Task1Run(const std::string& path) {
    if (path.empty()) {
        std::cout << "Путь не может быть пустым!" << std::endl;
        return;
    }
    const std::string out_path = "task1_out.bin";
    ShowBinary(path);
    if (!BuildNeighborProducts(path, out_path)) {
        std::cout << "Мало данных для произведений." << std::endl;
        return;
    }
    std::cout << "Произведения соседних:" << std::endl;
    ShowBinary(out_path);
}