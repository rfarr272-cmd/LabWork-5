#include <clocale>
#include <cstdlib>
#include <ctime>
#include <iostream>

#include "Task.h"

int main() {
    system("chcp 65001 > nul");
    std::setlocale(LC_ALL, "ru_RU.UTF-8");
    std::srand(std::time(0));

    int pick = -1;
    while (pick != 0) {
        std::cout << "\nМЕНЮ\n"
            << "Задание 1 — Бинарный: произведения соседних\n"
            << "Задание 2 — Бинарный: матрица n x n\n"
            << "Задание 3 — Структуры: конструкторы\n"
            << "Задание 4 — Текст: +1 к элементу\n"
            << "Задание 5 — Текст: сумма первого и мин.\n"
            << "Задание 6 — Текст: строки на букву\n"
            << "0 — Выход\n";

        pick = Task::AskInt("Выбор: ", 0, 6);

        switch (pick) {
        case 1: {
            int amount = Task::AskInt("Сколько чисел (1-50)? ", 1, 50);
            int lo = Task::AskInt("Минимум: ", -1000, 1000);
            int hi = Task::AskInt("Максимум: ", lo, 1000);
            if (Task::MakeBinary("task1.bin", amount, lo, hi)) {
                Task::Task1Run("task1.bin");
            }
            break;
        }
        case 2: {
            int amount = Task::AskInt("Сколько чисел в файл (1-100)? ", 1, 100);
            int lo = Task::AskInt("Минимум: ", -100, 100);
            int hi = Task::AskInt("Максимум: ", lo, 100);
            int dim = Task::AskInt("Размер матрицы n (1-20): ", 1, 20);
            if (Task::MakeBinary("task2.bin", amount, lo, hi)) {
                Task::Task2Run("task2.bin", dim);
            }
            break;
        }
        case 3: {
            if (Task::MakeItems("task3.bin")) {
                Task::Task3Run("task3.bin");
            }
            break;
        }
        case 4: {
            int amount = Task::AskInt("Сколько чисел (1-50)? ", 1, 50);
            int lo = Task::AskInt("Минимум: ", -1000, 1000);
            int hi = Task::AskInt("Максимум: ", lo, 1000);
            if (Task::MakeTextLines("task4_in.txt", amount, lo, hi)) {
                Task::Task4Run("task4_in.txt", "task4_out.txt");
            }
            break;
        }
        case 5: {
            int rows = Task::AskInt("Сколько строк (1-20)? ", 1, 20);
            int cols = Task::AskInt("Сколько чисел в строке (1-20)? ", 1, 20);
            int lo = Task::AskInt("Минимум: ", -1000, 1000);
            int hi = Task::AskInt("Максимум: ", lo, 1000);
            if (Task::MakeTextGrid("task5_in.txt", rows, cols, lo, hi)) {
                Task::Task5Run("task5_in.txt");
            }
            break;
        }
        case 6: {
            std::string src =
                Task::AskExistingFile("Имя существующего текстового файла: ");
            char letter = 0;
            while (true) {
                std::cout << "Буква: ";
                if (std::cin >> letter && std::cin.peek() == '\n') {
                    std::cin.ignore(10000, '\n');
                    break;
                }
                std::cout << "Нужен ровно один символ" << std::endl;
                std::cin.clear();
                std::cin.ignore(10000, '\n');
            }
            Task::Task6Run(src, "task6_out.txt", letter);
            break;
        }
        case 0: {
            std::cout << "Выход" << std::endl;
            break;
        }
        }
    }
    return 0;
}