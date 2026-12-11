
#!/bin/bash

set -e

cd "$(dirname "$0")/.."

mkdir -p results

CSV="results/timings.csv"

echo "version,dataset,processes,threads,run,read_seconds,analysis_seconds" > "$CSV"

run_test() {
    version=$1
    dataset=$2
    processes=$3
    threads=$4
    run=$5
    shift 5

    output=$("$@" "data/$dataset.csv")

    read_time=$(echo "$output" | awk '/^Read time:/ {print $3}')
    analysis_time=$(echo "$output" | awk '/^Analysis time:/ {print $3}')

    if [ -z "$read_time" ] || [ -z "$analysis_time" ]; then
        echo "ERROR: Timing not found for $version on $dataset"
        exit 1
    fi

    echo "$version,$dataset,$processes,$threads,$run,$read_time,$analysis_time" >> "$CSV"

    echo "$version | $dataset | run $run | read: $read_time | analysis: $analysis_time"
}

for dataset in small medium large
do
    echo ""
    echo "========== DATASET: $dataset =========="

    for run in 1 2 3 4 5
    do
        echo "--- Run $run ---"

        run_test sequential "$dataset" 1 1 "$run" ./sequential

        for threads in 1 2 4 6 8
        do
            run_test openmp "$dataset" 1 "$threads" "$run" \
                env OMP_NUM_THREADS="$threads" ./openmp
        done

        for processes in 1 2 4 6 8
        do
            run_test mpi "$dataset" "$processes" 1 "$run" \
                mpirun --oversubscribe -np "$processes" ./mpi
        done

        for config in "1 6" "2 3" "3 2" "6 1"
        do
            read -r processes threads <<< "$config"

            run_test hybrid "$dataset" "$processes" "$threads" "$run" \
                env OMP_NUM_THREADS="$threads" \
                mpirun --oversubscribe -np "$processes" ./hybrid
        done
    done
done

echo ""
echo "Benchmarking completed successfully."
echo "Results saved in $CSV"
