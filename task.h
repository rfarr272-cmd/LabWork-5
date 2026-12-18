#pragma once
#ifndef TASK_H_
#define TASK_H_

#include <string>

#include "item.h"

class Task {
public:
    static int AskInt(const std::string& text, int lo, int hi);
    static double AskDouble(const std::string& text, double lo, double hi);
    static std::string AskExistingFile(const std::string& text);

    static bool MakeBinary(const std::string& path, int amount, int lo,
        int hi);
    static void ShowBinary(const std::string& path);
    static bool MakeItems(const std::string& path);
    static bool MakeTextLines(const std::string& path, int amount, int lo,
        int hi);
    static bool MakeTextGrid(const std::string& path, int rows, int cols,
        int lo, int hi);

    static void Task1Run(const std::string& path);
    static void Task2Run(const std::string& path, int dim);
    static void Task3Run(const std::string& path);
    static void Task4Run(const std::string& src, const std::string& dst);
    static void Task5Run(const std::string& path);
    static void Task6Run(const std::string& src, const std::string& dst,
        char letter);

private:
    static bool BuildNeighborProducts(const std::string& src,
        const std::string& dst);
    static bool LoadSquare(const std::string& path, int grid[20][20], int dim);
    static void SwapMinColWithMaxRow(int grid[20][20], int dim);
    static void ShowGrid(const int grid[20][20], int dim);
    static bool BumpTextByOne(const std::string& src, const std::string& dst);
    static bool SumFirstAndMin(const std::string& path, int& head, int& low);
    static int FilterByLastChar(const std::string& src, const std::string& dst,
        char letter);
};

#endif  // TASK_H_