#include <gtest/gtest.h>
#include "qsort.h"
#include <vector>
#include <string>
#include "Array.h"


template<typename T>
void expectArrayEq(T* arr, int size, std::vector<T> expected) {
    for (int i = 0; i < size; ++i) {
        EXPECT_EQ(arr[i], expected[i]) << "Несовпадение на индексе " << i;
    }
}



TEST(HelloWorld, EnvironmentWorks) {
    EXPECT_EQ(1 + 1, 2);
}

TEST(HelloWorld, PrintsToStdout) {
    std::cout << "Hello, World!\n";
    SUCCEED();
}


TEST(QuickSortPrimitive, SortsIntAscending) {
    int arr[] = { 5, 2, 8, 1, 9, 3 };
    my_sort(arr, arr + 6, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 6, { 1, 2, 3, 5, 8, 9 });
}

TEST(QuickSortPrimitive, SortsIntDescending) {
    int arr[] = { 5, 2, 8, 1, 9, 3 };
    my_sort(arr, arr + 6, [](int a, int b) { return a > b; });
    expectArrayEq(arr, 6, { 9, 8, 5, 3, 2, 1 });
}

TEST(QuickSortPrimitive, SortsDouble) {
    double arr[] = { 3.14, 1.41, 2.71, 0.57 };
    my_sort(arr, arr + 4, [](double a, double b) { return a < b; });
    expectArrayEq(arr, 4, { 0.57, 1.41, 2.71, 3.14 });
}

TEST(QuickSortPrimitive, SortsChars) {
    char arr[] = { 'z', 'a', 'm', 'b' };
    my_sort(arr, arr + 4, [](char a, char b) { return a < b; });
    expectArrayEq(arr, 4, { 'a', 'b', 'm', 'z' });
}


TEST(QuickSortEdgeCases, SingleElement) {
    int arr[] = { 42 };
    my_sort(arr, arr + 1, [](int a, int b) { return a < b; });
    EXPECT_EQ(arr[0], 42);
}

TEST(QuickSortEdgeCases, TwoElementsSorted) {
    int arr[] = { 1, 2 };
    my_sort(arr, arr + 2, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 2, { 1, 2 });
}

TEST(QuickSortEdgeCases, TwoElementsReversed) {
    int arr[] = { 2, 1 };
    my_sort(arr, arr + 2, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 2, { 1, 2 });
}

TEST(QuickSortEdgeCases, AlreadySorted) {
    int arr[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 };
    my_sort(arr, arr + 17, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 17, { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 });
}

TEST(QuickSortEdgeCases, ReverseSorted) {
    int arr[] = { 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    my_sort(arr, arr + 17, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 17, { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 });
}

TEST(QuickSortEdgeCases, AllIdentical) {
    int arr[] = { 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5 };
    my_sort(arr, arr + 17, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 17, { 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5 });
}

TEST(QuickSortEdgeCases, ManyDuplicates) {
    int arr[] = { 3, 1, 3, 2, 1, 3, 2, 2, 1 };
    my_sort(arr, arr + 9, [](int a, int b) { return a < b; });
    expectArrayEq(arr, 9, { 1, 1, 1, 2, 2, 2, 3, 3, 3 });
}

TEST(QuickSortEdgeCases, SizeEqualsThreshold) {
    std::vector<int> v(16, 0);
    for (int i = 0; i < 16; ++i) v[i] = 16 - i;
    my_sort(v.begin(), v.end(), [](int a, int b) { return a < b; });
    for (int i = 0; i < 16; ++i) EXPECT_EQ(v[i], i + 1);
}



TEST(QuickSortNonTrivial, SortsStrings) {
    std::string arr[] = { "banana", "apple", "cherry", "date", "elderberry" };
    my_sort(arr, arr + 5, [](const std::string& a, const std::string& b) {
        return a < b;
        });
    expectArrayEq(arr, 5, { "apple", "banana", "cherry", "date", "elderberry" });
}


TEST(QuickSortCustomContainer, SortsDynamicArray) {
    Array<int> arr;
    arr.insert(5);
    arr.insert(2);
    arr.insert(8);
    arr.insert(1);
    arr.insert(9);

    my_sort(arr.begin(), arr.end(), [](int a, int b) { return a < b; });

    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 5);
    EXPECT_EQ(arr[3], 8);
    EXPECT_EQ(arr[4], 9);
}