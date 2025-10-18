#include "../common/common.h"
#include <iostream>
#include <cstdlib>

void bubbleSortSerial(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                std::swap(array[j], array[j + 1]);
            }
        }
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
    if (!array) {
        std::cerr << "Error: Memory allocation failed." << std::endl;
        return EXIT_FAILURE;
    }

    stopwatch timer;
    timer.start();
    bubbleSortSerial(array, size);
    timer.stop();

    double elapsed = timer.getTime();
    bool sorted = isSorted(array, size);

    std::cout << "bss," << size << "," << seed << "," << elapsed << ",1,"
          << (sorted ? "SUCCESS" : "FAILED") << std::endl;

    delete[] array;
    return EXIT_SUCCESS;
}