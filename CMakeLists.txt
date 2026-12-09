cmake_minimum_required(VERSION 3.20)
project(qsort_lab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests tests/tests_hello.cpp)
target_include_directories(tests PRIVATE include)
target_link_libraries(tests PRIVATE GTest::gtest_main)


add_executable(benchmark tests/benchmark.cpp)
target_include_directories(benchmark PRIVATE include)


add_executable(find_best tests/find_best.cpp)
target_include_directories(find_best PRIVATE include)

add_executable(crossover_benchmark tests/crossover_benchmark.cpp)
target_include_directories(crossover_benchmark PRIVATE include)

include(GoogleTest)
gtest_discover_tests(tests)