#include "common/common.h"
#include <algorithm>
#include <iostream>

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
    std::sort(array, array + size);
    timer.stop();

    double elapsed = timer.getTime();
    bool sorted = isSorted(array, size);

    std::cout << "reference," << size << "," << seed << "," << elapsed << ",1,"
          << (sorted ? "SUCCESS" : "FAILED") << std::endl;

    delete[] array;
    return EXIT_SUCCESS;
}