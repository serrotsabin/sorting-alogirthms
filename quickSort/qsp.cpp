#include "../common/common.h"
#include <omp.h>
#include <iostream>

int partition(int* array, int low, int high) {
    int pivot = array[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; ++j) {
        if (array[j] <= pivot) {
            ++i;
            std::swap(array[i], array[j]);
        }
    }
    std::swap(array[i + 1], array[high]);
    return i + 1;
}

void quickSortParallel(int* array, int low, int high, int depth = 0) {
    if (low < high) {
        int pi = partition(array, low, high);

        if (depth < 4) { // Limit depth to avoid too many threads
#pragma omp task shared(array)
            quickSortParallel(array, low, pi - 1, depth + 1);

#pragma omp task shared(array)
            quickSortParallel(array, pi + 1, high, depth + 1);
#pragma omp taskwait
        } else {
            quickSortParallel(array, low, pi - 1, depth + 1);
            quickSortParallel(array, pi + 1, high, depth + 1);
        }
    }
}

int main(int argc, char** argv) {
    int numThreads = 4;
    int size, seed;

    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " [array_size] [random_seed] [num_threads (optional)]" << std::endl;
        return EXIT_FAILURE;
    }

    size = std::stoi(argv[1]);
    seed = std::stoi(argv[2]);
    if (argc >= 4) numThreads = std::stoi(argv[3]);

    int* array = randNumArray(size, seed);
    if (!array) return EXIT_FAILURE;

    omp_set_num_threads(numThreads);

    stopwatch timer;
    timer.start();
#pragma omp parallel
    {
#pragma omp single
        quickSortParallel(array, 0, size - 1);
    }
    timer.stop();

    double elapsed = timer.getTime();
    bool sorted = isSorted(array, size);

    std::cout << "qsp," << size << "," << seed << "," << elapsed << "," << numThreads << ","
              << (sorted ? "SUCCESS" : "FAILED") << std::endl;

    delete[] array;
    return EXIT_SUCCESS;
}
