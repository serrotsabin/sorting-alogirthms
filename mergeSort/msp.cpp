#include "../common/common.h"
#include <omp.h>
#include <iostream>

void merge(int* array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; i++) L[i] = array[left + i];
    for (int j = 0; j < n2; j++) R[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) array[k++] = L[i++];
        else array[k++] = R[j++];
    }
    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSortParallel(int* array, int left, int right, int depth = 0) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        if (depth < 4) { // limit depth to avoid too many threads
#pragma omp task shared(array)
            mergeSortParallel(array, left, mid, depth + 1);
#pragma omp task shared(array)
            mergeSortParallel(array, mid + 1, right, depth + 1);
#pragma omp taskwait
        } else {
            mergeSortParallel(array, left, mid, depth + 1);
            mergeSortParallel(array, mid + 1, right, depth + 1);
        }

        merge(array, left, mid, right);
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " [array_size] [seed] [num_threads(optional)]" << std::endl;
        return -1;
    }

    int size = std::stoi(argv[1]);
    int seed = std::stoi(argv[2]);
    int numThreads = (argc >= 4) ? std::stoi(argv[3]) : 0;

    if (numThreads > 0)
        omp_set_num_threads(numThreads);
    else
        numThreads = omp_get_max_threads();

    int* array = randNumArray(size, seed);

    stopwatch timer;
    timer.start();
#pragma omp parallel
    {
#pragma omp single nowait
        mergeSortParallel(array, 0, size - 1);
    }
    timer.stop();

    double elapsed = timer.getTime();
    bool sorted = isSorted(array, size);

    std::cout << "msp," << size << "," << seed << "," << elapsed
              << "," << numThreads << "," << (sorted ? "SUCCESS" : "FAILED") << std::endl;

    delete[] array;
    return 0;
}
