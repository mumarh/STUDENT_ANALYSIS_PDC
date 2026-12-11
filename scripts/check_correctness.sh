
#!/bin/bash

set -e

cd "$(dirname "$0")/.."

mkdir -p results

echo "Starting correctness testing..."

for dataset in small medium large
do
    echo ""
    echo "Testing dataset: $dataset"

    ./sequential "data/$dataset.csv" > "results/${dataset}_sequential.txt"

    OMP_NUM_THREADS=4 ./openmp "data/$dataset.csv" > "results/${dataset}_openmp.txt"

    mpirun --oversubscribe -np 4 ./mpi "data/$dataset.csv" > "results/${dataset}_mpi.txt"

    OMP_NUM_THREADS=2 mpirun --oversubscribe -np 2 ./hybrid "data/$dataset.csv" > "results/${dataset}_hybrid.txt"

    # Remove timing lines before comparing results
    for version in sequential openmp mpi hybrid
    do
        grep -v -E "^(Read time|Analysis time):" \
        "results/${dataset}_${version}.txt" \
        > "results/${dataset}_${version}_check.txt"
    done

    diff -u "results/${dataset}_sequential_check.txt" \
            "results/${dataset}_openmp_check.txt"

    diff -u "results/${dataset}_sequential_check.txt" \
            "results/${dataset}_mpi_check.txt"

    diff -u "results/${dataset}_sequential_check.txt" \
            "results/${dataset}_hybrid_check.txt"

    echo "PASS: $dataset"
done

echo ""
echo "All correctness comparisons passed."
