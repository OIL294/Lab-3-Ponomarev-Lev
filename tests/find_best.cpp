#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <map>
#include <cmath>
#include <windows.h>
#include "qsort.h"

// НЕ ИСПОЛЬЗОВАТЬ. V2 БЕНЧМАРКА, СТАРАЯ

int get_nearest_threshold(int actual_th) {
    std::vector<int> canonical = { 2, 4, 8, 16, 32, 64 };
    int nearest = canonical[0];
    int min_diff = std::abs(actual_th - canonical[0]);
    for (int c : canonical) {
        int diff = std::abs(actual_th - c);
        if (diff < min_diff) {
            min_diff = diff;
            nearest = c;
        }
    }
    return nearest;
}

void warmUp(int duration_ms = 100) {
    //volatile double sink = 0.0;
    //auto start = std::chrono::high_resolution_clock::now();
    //while (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - start).count() < duration_ms) {
    //    for (int i = 0; i < 10000; ++i) {
    //        sink += i * 0.5;
    //    }
    //}
}

std::vector<int> makeArray(int size) {
    std::vector<int> arr(size);
    std::mt19937 gen(42);
    std::uniform_int_distribution<> dist(0, 1000000);
    for (int i = 0; i < size; ++i) arr[i] = dist(gen);
    return arr;

    //std::vector<int> arr(size);
//for (int i = 0; i < size; ++i) {
//    arr[i] = size - i;
//}
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::ofstream out("top5_results_canonical.csv");
    out << "array_size,rank,actual_threshold,nearest_canonical,avg_time_ms,points_awarded\n";

    std::map<int, int> threshold_scores;

    std::cout << "Поиск лучшего порога (с приведением к ближайшему из 2,4,8,16,32,64).\n";
    std::cout << "=================================================================\n";

    const int TESTS_COUNT = 3;

    for (int size = 100; size <= 3100; size += 500) {

        std::vector<int> masterArr = makeArray(size);
        std::vector<int> workArr(size);
        std::vector<std::pair<double, int>> results;

        for (int th = 2; th <= 32; th += 2) {
            double total_time = 0.0;

            for (int test = 0; test < TESTS_COUNT; ++test) {
                warmUp();
                std::copy(masterArr.begin(), masterArr.end(), workArr.begin());

                INSERTION_THRESHOLD = th;
                auto comp = [](int a, int b) { return a < b; };

                auto start = std::chrono::high_resolution_clock::now();
                my_sort(workArr.begin(), workArr.end(), comp);
                auto end = std::chrono::high_resolution_clock::now();

                total_time += std::chrono::duration<double, std::milli>(end - start).count();
            }

            double avg_time = total_time / TESTS_COUNT;
            results.push_back({ avg_time, th });
        }

        std::sort(results.begin(), results.end());

        std::cout << "\nРазмер массива: " << size << " элементов\n";
        std::cout << "Топ-5 лучших порогов:\n";

        for (int i = 0; i < 5 && i < results.size(); ++i) {
            int actual_th = results[i].second;
            double avg_time = results[i].first;
            int canonical_th = get_nearest_threshold(actual_th);
            int points = 5 - i;

            std::cout << "  " << (i + 1) << " место: порог = " << std::setw(2) << actual_th
                << " (канонический: " << std::setw(2) << canonical_th << ")"
                << ", время = " << std::fixed << std::setprecision(3) << avg_time << " мс"
                << " (+" << points << " очков)\n";

            out << size << "," << (i + 1) << "," << actual_th << "," << canonical_th << "," << avg_time << "," << points << "\n";
            threshold_scores[canonical_th] += points;
        }
    }

    out.close();

    std::cout << "=================================================================\n";
    std::cout << "ИТОГОВАЯ СТАТИСТИКА (Сумма очков у канонических порогов)\n";
    std::cout << "=================================================================\n";

    std::vector<std::pair<int, int>> scores_vec(threshold_scores.begin(), threshold_scores.end());
    std::sort(scores_vec.begin(), scores_vec.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
        });

    for (const auto& pair : scores_vec) {
        std::cout << "Порог " << std::setw(2) << pair.first << " : набрал " << pair.second << " очков\n";
    }

    if (!scores_vec.empty()) {
        std::cout << "=================================================================\n";
        std::cout << "ПОБЕДИТЕЛЬ: Оптимальный канонический порог = " << scores_vec[0].first << "\n";
    }

    return 0;
}