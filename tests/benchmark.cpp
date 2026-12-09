#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <algorithm>
#include <windows.h>
#include "qsort.h"


// НЕ ИСПОЛЬЗОВАТЬ. V1 БЕНЧМАРКА, СТАРАЯ

void warmUp(int duration_ms = 50) {
    static std::vector<char> cache_flusher(64 * 1024 * 1024, 0);
    for (size_t i = 0; i < cache_flusher.size(); i += 64) {
        cache_flusher[i]++;
    }

    volatile double sink = 0.0;
    auto start = std::chrono::high_resolution_clock::now();
    while (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start).count() < duration_ms) {
        for (int i = 0; i < 10000; ++i) {
            sink += i * 0.5;
        }
    }
}

std::vector<int> makeArray(int size) {
    std::vector<int> arr(size);
    std::mt19937 gen(42);
    std::uniform_int_distribution<> dist(0, 1000000);
    for (int i = 0; i < size; ++i) arr[i] = dist(gen);
    return arr;
}

double measureSort(std::vector<int> arr, int threshold) {
    INSERTION_THRESHOLD = threshold;
    auto comp = [](int a, int b) { return a < b; };

    auto start = std::chrono::high_resolution_clock::now();
    my_sort(arr.begin(), arr.end(), comp);
    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double, std::milli>(end - start).count();
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::ofstream out("results_3d.csv");
    out << "size,threshold,avg_time_ms\n";

    int repeats = 25;

    for (int size = 1000; size <= 31000; size += 5000) {

        std::cout << "Текущий размер: " << size << " элементов\n";

        for (int th = 2; th <= 64; th *= 2) {

            double total_time = 0.0;

            for (int r = 0; r < repeats; ++r) {
                warmUp(); 
                auto arr = makeArray(size);
                total_time += measureSort(arr, th);
            }

            double avg_time = total_time / repeats;

            std::cout << "  Порог: " << th << " -> Среднее время: " << avg_time << " мс\n";
            out << size << "," << th << "," << avg_time << "\n";
        }
        std::cout << "-----------------------------------\n";
    }

    out.close();
    std::cout << "Готово! Данные сохранены в results_3d.csv\n";
    return 0;
}