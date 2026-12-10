#include "Sequence.hpp"
#include "DynamicArray.hpp"
#include <iostream>
#include <chrono>
#include <fstream>

long long BenchmarkRawPointersContainer(size_t count) {
    auto start = std::chrono::steady_clock::now();
    {
        DynamicArray<int> array;
        for (size_t i = 0; i < count; i++) {
            array.Add(i);
        }
    }
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    return duration.count();
}

long long BenchmarkUnqPointersContainer(size_t count) {
    auto start = std::chrono::steady_clock::now();
    {
        Sequence<int> seq;
        for (size_t i = 0; i < count; i++) {
            seq.Add(i);
        }
    }
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    return duration.count();
}

void Sort(long long* array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        for (size_t j = size - i - 1; j > 0; j--) {
            if (array[j] < array[j - 1]) {
                long long temp = array[j];
                array[j] = array[j - 1];
                array[j - 1] = temp;
            }
        }
    }
}

long long BenchmarkRawPointers(size_t count) {
    volatile long long sum = 0;
    auto start = std::chrono::steady_clock::now();
    for (size_t i = 0; i < count; i++) {
        int *ptr = new int(i);
        int value = *ptr;
        sum += value;
        delete ptr;
    }
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    return duration.count();
}

long long BenchmarkUnqPointers(size_t count) {
    volatile long long sum = 0;
    auto start = std::chrono::steady_clock::now();
    for (size_t i = 0; i < count; i++) {
        UnqPtr<int> ptr(i);
        int value = *ptr;
        sum += value;
    }
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    return duration.count();
}

int main() {
    std::ofstream file("benchmark.csv");
    if (!file.is_open()) {
        std::cerr << "Could not open benchmark.csv for writing\n";
        return 1;
    }

    const size_t counts[] = {10, 100, 1000, 10000, 100000, 1000000, 10000000};
    constexpr size_t countsSize = sizeof(counts) / sizeof(counts[0]);
    constexpr size_t runs = 21;

    long long ptrTimes[countsSize];
    long long unqPtrTimes[countsSize];

    for (size_t i = 0; i < countsSize; i++) {
        long long ptrTimeOne[runs];
        long long unqPtrTimeOne[runs];

        for (size_t j = 0; j < runs; j++) {
            if (j % 2 == 0) {
                ptrTimeOne[j] = BenchmarkRawPointers(counts[i]);
                unqPtrTimeOne[j] = BenchmarkUnqPointers(counts[i]);
            } else {
                unqPtrTimeOne[j] = BenchmarkUnqPointers(counts[i]);
                ptrTimeOne[j] = BenchmarkRawPointers(counts[i]);
            }
        }

        Sort(ptrTimeOne, runs);
        ptrTimes[i] = ptrTimeOne[runs / 2];

        Sort(unqPtrTimeOne, runs);
        unqPtrTimes[i] = unqPtrTimeOne[runs / 2];
    }

    long long ptrTimesContainer[countsSize];
    long long unqPtrTimesContainer[countsSize];

    for (size_t i = 0; i < countsSize; i++) {
        long long ptrTimeOneContainer[runs];
        long long unqPtrTimeOneContainer[runs];

        for (size_t j = 0; j < runs; j++) {
            if (j % 2 == 0) {
                ptrTimeOneContainer[j] = BenchmarkRawPointersContainer(counts[i]);
                unqPtrTimeOneContainer[j] = BenchmarkUnqPointersContainer(counts[i]);
            } else {
                unqPtrTimeOneContainer[j] = BenchmarkUnqPointersContainer(counts[i]);
                ptrTimeOneContainer[j] = BenchmarkRawPointersContainer(counts[i]);
            }
        }

        Sort(ptrTimeOneContainer, runs);
        ptrTimesContainer[i] = ptrTimeOneContainer[runs / 2];

        Sort(unqPtrTimeOneContainer, runs);
        unqPtrTimesContainer[i] = unqPtrTimeOneContainer[runs / 2];
    }

    file << "benchmark,elements_count,raw_pointers,unique_pointers,time_unit\n";

    for (size_t i = 0; i < countsSize; i++) {
        file << "individual," << counts[i] << ","
             << ptrTimes[i] << "," << unqPtrTimes[i] << ",ns\n";
    }

    for (size_t i = 0; i < countsSize; i++) {
        file << "container," << counts[i] << ","
             << ptrTimesContainer[i] << "," << unqPtrTimesContainer[i] << ",us\n";
    }

    std::cout << "Benchmark results saved to benchmark.csv\n";
    return 0;
}
