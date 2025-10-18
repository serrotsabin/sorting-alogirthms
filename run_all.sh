#!/bin/bash

# Array sizes to benchmark
ARRAY_SIZES=(100 1000 10000 50000 100000 500000 1000000 5000000 10000000)
SEED=42
NUM_THREADS=8

# CSV output file
OUTPUT_FILE="benchmarks.csv"
echo "algorithm,array_size,seed,time_seconds,threads,validation" > $OUTPUT_FILE

# Check if hyperthreading is requested
if [ "$1" == "--ht" ]; then
    ENABLE_HT=1
else
    ENABLE_HT=0
fi

for SIZE in "${ARRAY_SIZES[@]}"; do
    echo "Running benchmarks for array size: $SIZE"

    # Bubble Sort (skip if size > 100000)
    if [ $SIZE -le 100000 ]; then
        ./bss $SIZE $SEED | tee -a $OUTPUT_FILE
        ./bsp $SIZE $SEED $NUM_THREADS | tee -a $OUTPUT_FILE
    else
        echo "Skipping Bubble Sort for size $SIZE (too slow)"
    fi

    # Merge Sort Serial & Parallel
    ./mss $SIZE $SEED | tee -a $OUTPUT_FILE
    ./msp $SIZE $SEED $NUM_THREADS | tee -a $OUTPUT_FILE

    # Quick Sort Serial & Parallel
    ./qss $SIZE $SEED | tee -a $OUTPUT_FILE
    ./qsp $SIZE $SEED $NUM_THREADS | tee -a $OUTPUT_FILE

    # Reference STL Sort
    ./reference $SIZE $SEED | tee -a $OUTPUT_FILE

    # Hyperthreading parallel run (16 threads)
    if [ $ENABLE_HT -eq 1 ]; then
        echo "Running parallel hyperthreaded (16 threads) for array size: $SIZE"
        ./msp $SIZE $SEED 16 | tee -a $OUTPUT_FILE
        ./qsp $SIZE $SEED 16 | tee -a $OUTPUT_FILE
    fi

    echo "---------------------------------------------"
done

echo "Benchmarking complete. Results saved to $OUTPUT_FILE"
