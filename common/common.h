#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <chrono>
#include <cstdlib>
#include <algorithm>

class stopwatch {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> start_time, end_time;
    bool running = false;

public:
    void start();
    void stop();
    double getTime() const;
};

int* randNumArray(int size, int seed);

bool isSorted(int* arr, int size);

#endif
