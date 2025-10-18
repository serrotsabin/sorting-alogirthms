#include "../common/common.h"
#include <omp.h>
#include <iostream>

void bubbleSortParallel(int *array, int size)
{
  bool sorted = false;

  while (!sorted)
  {
    sorted = true;

    // Odd phase
    bool localSorted = true;
#pragma omp parallel for
    for (int i = 1; i < size - 1; i += 2)
    {
      if (array[i] > array[i + 1])
      {
        std::swap(array[i], array[i + 1]);
        localSorted = false;
      }
    }
    if (!localSorted)
      sorted = false;

    // Even phase
    localSorted = true;
#pragma omp parallel for
    for (int i = 0; i < size - 1; i += 2)
    {
      if (array[i] > array[i + 1])
      {
        std::swap(array[i], array[i + 1]);
        localSorted = false;
      }
    }
    if (!localSorted)
      sorted = false;
  }
}

int main(int argc, char **argv)
{
  if (argc < 3)
  {
    std::cerr << "Usage: " << argv[0]
              << " [array_size] [seed] [num_threads (optional)]" << std::endl;
    return -1;
  }

  int size = std::stoi(argv[1]);
  int seed = std::stoi(argv[2]);
  int numThreads = (argc >= 4) ? std::stoi(argv[3]) : 0;

  if (size < 1)
  {
    std::cerr << "Array size must be at least 1" << std::endl;
    return -1;
  }

  if (numThreads > 0)
    omp_set_num_threads(numThreads);
  else
    numThreads = omp_get_max_threads();

  int *array = randNumArray(size, seed);

  stopwatch timer;
  timer.start();
  bubbleSortParallel(array, size);
  timer.stop();

  double elapsed = timer.getTime();
  bool sorted = isSorted(array, size);

  std::cout << "bsp," << size << "," << seed << "," << elapsed
            << "," << numThreads << "," << (sorted ? "SUCCESS" : "FAILED") << std::endl;

  delete[] array;
  return 0;
}
