#include <iostream>
#include <vector>
#include <random>
#include <fstream>
#include <string>
#include <cstdlib> 
#include <chrono> 
#include <windows.h> 
#include "qsort.h"

// ПОСЛЕДНИЙ БЕНЧМАРК, САМЫЙ ХОРОШИЙ

double PCFreq = 0.0;
__int64 CounterStart = 0;
void StartCounter() {
    LARGE_INTEGER li;
    QueryPerformanceFrequency(&li);
    PCFreq = double(li.QuadPart) / 1000.0;
    QueryPerformanceCounter(&li);
    CounterStart = li.QuadPart;
}
double GetCounter() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return double(li.QuadPart - CounterStart) / PCFreq;
}

void warmUpCPU(int seconds = 5) {
    volatile double sink = 0.0;
    auto start = std::chrono::high_resolution_clock::now();
    while (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - start).count() < seconds) {
        for (int i = 0; i < 100000; ++i) {
            sink += i * 0.5;
        }
    }
}

std::vector<int> makeArray(int size, std::mt19937& gen) {
    std::vector<int> arr(size);
    std::uniform_int_distribution<> dist(0, 1000000);
    for (int i = 0; i < size; ++i) {
        arr[i] = dist(gen);
    }
    return arr;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    warmUpCPU(5);

    std::mt19937 gen(42);

    const char* userProfile = std::getenv("USERPROFILE");
    std::string desktopPath = (userProfile != nullptr)
        ? std::string(userProfile) + "\\Desktop\\crossover_data.csv"
        : "crossover_data.csv";

    std::ofstream out(desktopPath);
    if (!out.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл!\n";
        return 1;
    }

    out << "size,insertion_time_ms,quicksort_time_ms\n";
    auto comp = [](int a, int b) { return a < b; };

    int repeats = 10000;
    INSERTION_THRESHOLD = 1;

    std::cout << "Сбор данных...\n";

    for (int k = 3; k <= 64; k += 1) {
        double ins_total = 0.0;
        double qs_total = 0.0;

        for (int r = 0; r < repeats; ++r) {
            auto arr = makeArray(k, gen);

            auto arr_ins = arr;
            StartCounter();
            insertionSort(arr_ins.begin(), arr_ins.end(), comp);
            ins_total += GetCounter();

            auto arr_qs = arr;
            
            StartCounter();
            my_sort(arr_qs.begin(), arr_qs.end(), comp);
            qs_total += GetCounter();
        }

        double ins_avg = ins_total / repeats;
        double qs_avg = qs_total / repeats;

        std::cout << "Размер " << k << ": Insertion = " << ins_avg << " ms, QuickSort = " << qs_avg << " ms\n";
        out << k << "," << ins_avg << "," << qs_avg << "\n";
    }

    out.close();
    std::cout << "\nГотово! Данные сохранены на Рабочий стол.\n";
    return 0;
}