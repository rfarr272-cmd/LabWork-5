#include "Task.h"

#include <cstring>
#include <fstream>
#include <iostream>

bool Task::MakeItems(const std::string& path) {
    int amount = AskInt("Сколько игрушек (1-20)? ", 1, 20);
    std::ofstream fout(path, std::ios::binary | std::ios::trunc);
    if (!fout.is_open()) {
        std::cout << "Не открыть файл " << path << std::endl;
        return false;
    }
    for (int i = 0; i < amount; ++i) {
        Item it;
        std::cout << "\nИгрушка №" << i + 1 << std::endl;
        while (true) {
            std::cout << "Название: ";
            std::cin.getline(it.title, 50);
            if (it.title[0] != '\0') {
                break;
            }
            std::cout << "Название пустое!" << std::endl;
        }
        it.cost = AskDouble("Цена (руб): ", 1.0, 100000.0);
        it.age_from = AskInt("Возраст от (0-18): ", 0, 18);
        it.age_to = AskInt("Возраст до: ", it.age_from, 18);
        fout.write(reinterpret_cast<const char*>(&it), sizeof(Item));
    }
    fout.close();
    return true;
}

void Task::Task3Run(const std::string& path) {
    if (path.empty()) {
        std::cout << "Путь не может быть пустым!" << std::endl;
        return;
    }
    std::ifstream fin(path, std::ios::binary);
    if (!fin.is_open()) {
        std::cout << "Не открыть файл!" << std::endl;
        return;
    }
    Item it;
    bool any = false;
    std::cout << "\nКонструкторы:" << std::endl;
    while (fin.read(reinterpret_cast<char*>(&it), sizeof(Item))) {
        if (std::strstr(it.title, "Конструктор") != nullptr ||
            std::strstr(it.title, "конструктор") != nullptr) {
            std::cout << it.title << " — от " << it.age_from << " до "
                << it.age_to << " лет" << std::endl;
            any = true;
        }
    }
    fin.close();
    if (!any) {
        std::cout << "Конструктор не найден" << std::endl;
    }
}