#pragma once

#include <utility>
#include <cstddef>



inline std::ptrdiff_t INSERTION_THRESHOLD = 16;

// Вставки
template<typename T, typename Compare>
void insertionSort(T first, T last, Compare comp) {
    for (T i = first + 1; i < last; ++i) {
        auto key = std::move(*i);
        T j = i;
        while (j > first && comp(key, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }
        *j = std::move(key);
    }
}

// Медиана
template<typename T, typename Compare>
void medianOfThree(T first, T last, Compare comp) {
    T mid = first + (last - first) / 2;
    T lastEl = last - 1;

    if (comp(*mid, *first)) std::swap(*mid, *first);
    if (comp(*lastEl, *mid))   std::swap(*lastEl, *mid);
    if (comp(*mid, *first)) std::swap(*mid, *first);

    std::swap(*first, *mid);
}


// Деление Хоара
template<typename T, typename Compare>
T partitionHoare(T first, T last, Compare comp) {
    medianOfThree(first, last, comp);

    T i = first + 1;
    T j = last - 1;
    while (true) {
        while (comp(*i, *first)) ++i;
        while (comp(*first, *j)) --j;
        if (i >= j) return j;
        std::swap(*i, *j);
        ++i;
        --j;
    }
}


// Сортировка
template<typename T, typename Compare>
void my_sort(T first, T last, Compare comp) {
    while (last - first > INSERTION_THRESHOLD) {

        if (last - first < 3) break;

        T split = partitionHoare(first, last, comp);

        if (split == last - 1) {
            --last;
            continue;
        }

        if (split - first + 1 < last - split - 1) {
            my_sort(first, split + 1, comp);
            first = split + 1;
        }
        else {
            my_sort(split + 1, last, comp);
            last = split + 1;
        }
    }
    insertionSort(first, last, comp);
}
