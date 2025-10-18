#include "../common/common.h"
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

void quickSortSerial(int* array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSortSerial(array, low, pi - 1);
        quickSortSerial(array, pi + 1, high);
    }
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " [array_size] [random_seed]" << std::endl;
        return EXIT_FAILURE;
    }

    int size = std::stoi(argv[1]);
    int seed = std::stoi(argv[2]);

    int* array = randNumArray(size, seed);
    if (!array) return EXIT_FAILURE;

    stopwatch timer;
    timer.start();
    quickSortSerial(array, 0, size - 1);
    timer.stop();

    double elapsed = timer.getTime();
    bool sorted = isSorted(array, size);

    std::cout << "qss," << size << "," << seed << "," << elapsed << ",1,"
          << (sorted ? "SUCCESS" : "FAILED") << std::endl;

    delete[] array;
    return EXIT_SUCCESS;
}
