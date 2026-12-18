#include "Task.h"

#include <fstream>
#include <iostream>

bool Task::LoadSquare(const std::string& path, int grid[20][20], int dim) {
    std::ifstream fin(path, std::ios::binary);
    if (!fin.is_open()) {
        std::cout << "Не открыть файл!" << std::endl;
        return false;
    }
    for (int r = 0; r < dim; ++r) {
        for (int c = 0; c < dim; ++c) {
            grid[r][c] = 0;
            int v = 0;
            if (fin.read(reinterpret_cast<char*>(&v), sizeof(int))) {
                grid[r][c] = v;
            }
        }
    }
    fin.close();
    return true;
}

void Task::SwapMinColWithMaxRow(int grid[20][20], int dim) {
    for (int c = 0; c < dim; ++c) {
        int best = 0;
        for (int r = 1; r < dim; ++r) {
            if (grid[r][c] < grid[best][c]) {
                best = r;
            }
        }
        int top = grid[best][0];
        for (int k = 1; k < dim; ++k) {
            if (grid[best][k] > top) {
                top = grid[best][k];
            }
        }
        grid[best][c] = top;
    }
}

void Task::ShowGrid(const int grid[20][20], int dim) {
    for (int r = 0; r < dim; ++r) {
        for (int c = 0; c < dim; ++c) {
            std::cout << grid[r][c] << "\t";
        }
        std::cout << std::endl;
    }
}

void Task::Task2Run(const std::string& path, int dim) {
    if (path.empty()) {
        std::cout << "Путь не может быть пустым!" << std::endl;
        return;
    }
    if (dim <= 0 || dim > 20) {
        std::cout << "Неверный размер!" << std::endl;
        return;
    }
    int grid[20][20] = { 0 };
    if (!LoadSquare(path, grid, dim)) {
        return;
    }
    std::cout << "\nМатрица до:" << std::endl;
    ShowGrid(grid, dim);
    SwapMinColWithMaxRow(grid, dim);
    std::cout << "\nМатрица после:" << std::endl;
    ShowGrid(grid, dim);
}