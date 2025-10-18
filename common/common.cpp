#include "common.h"

void stopwatch::start() {
    running = true;
    start_time = std::chrono::high_resolution_clock::now();
}

void stopwatch::stop() {
    if (running) {
        end_time = std::chrono::high_resolution_clock::now();
        running = false;
    }
}

double stopwatch::getTime() const {
    std::chrono::duration<double> elapsed = end_time - start_time;
    return elapsed.count();
}

int* randNumArray(int size, int seed) {
    srand(seed);
    int* array = new int[size];
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000000;
    }
    return array;
}

bool isSorted(int* arr, int size) {
    for (int i = 1; i < size; ++i) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}
