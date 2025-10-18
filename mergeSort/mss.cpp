#include "../common/common.h"
#include <iostream>

void merge(int* array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = new int[n1];
    int* R = new int[n2];

    for (int i = 0; i < n1; i++) L[i] = array[left + i];
    for (int i = 0; i < n2; i++) R[i] = array[mid + 1 + i];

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

void mergeSortSerial(int* array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortSerial(array, left, mid);
        mergeSortSerial(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " [array_size] [seed]" << std::endl;
        return -1;
    }

    int size = std::stoi(argv[1]);
    int seed = std::stoi(argv[2]);

    int* array = randNumArray(size, seed);

    stopwatch timer;
    timer.start();
    mergeSortSerial(array, 0, size - 1);
    timer.stop();

    double elapsed = timer.getTime();
    bool sorted = isSorted(array, size);

    std::cout << "mss," << size << "," << seed << "," << elapsed << ","
              << "1" << "," << (sorted ? "SUCCESS" : "FAILED") << std::endl;

    delete[] array;
    return 0;
}
