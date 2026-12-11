#include "common.h"
#include <mpi.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(int argc, char **argv)
{
    int provided = 0;
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    if (provided < MPI_THREAD_FUNNELED) {
        fprintf(stderr, "MPI does not provide MPI_THREAD_FUNNELED.\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (argc != 2) {
        if (rank == 0) fprintf(stderr, "Usage: %s input.csv\n", argv[0]);
        MPI_Finalize();
        return 1;
    }

    Student *all = NULL;
    long long n = 0;
    double read_time = 0.0;
    if (rank == 0) {
        double r0 = MPI_Wtime();
        if (read_students_csv(argv[1], &all, &n) != 0)
            MPI_Abort(MPI_COMM_WORLD, 1);
        read_time = MPI_Wtime() - r0;
        if (n > INT_MAX / (int)sizeof(Student)) {
            fprintf(stderr, "Dataset too large for this Scatterv implementation.\n");
            MPI_Abort(MPI_COMM_WORLD, 2);
        }
    }

    MPI_Bcast(&n, 1, MPI_LONG_LONG_INT, 0, MPI_COMM_WORLD);

    int *counts = malloc((size_t)size * sizeof(int));
    int *displs = malloc((size_t)size * sizeof(int));
    if (!counts || !displs) MPI_Abort(MPI_COMM_WORLD, 3);

    long long base = n / size, rem = n % size, offset = 0;
    for (int r = 0; r < size; ++r) {
        long long nr = base + (r < rem ? 1 : 0);
        counts[r] = (int)(nr * (long long)sizeof(Student));
        displs[r] = (int)(offset * (long long)sizeof(Student));
        offset += nr;
    }

    long long local_n = base + (rank < rem ? 1 : 0);
    Student *local = malloc((size_t)(local_n ? local_n : 1) * sizeof(Student));
    if (!local) MPI_Abort(MPI_COMM_WORLD, 4);

    MPI_Barrier(MPI_COMM_WORLD);
    double t0 = MPI_Wtime();

    MPI_Scatterv(all, counts, displs, MPI_BYTE,
                 local, (int)(local_n * (long long)sizeof(Student)),
                 MPI_BYTE, 0, MPI_COMM_WORLD);

    Stats process_stats;
    stats_init(&process_stats);

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int nt = omp_get_num_threads();
        long long begin = (local_n * tid) / nt;
        long long end = (local_n * (tid + 1)) / nt;

        Stats thread_stats;
        analyze_range(local + begin, end - begin, &thread_stats);

        #pragma omp critical
        merge_stats(&process_stats, &thread_stats);
    }

    Stats *all_stats = NULL;
    if (rank == 0) {
        all_stats = malloc((size_t)size * sizeof(Stats));
        if (!all_stats) MPI_Abort(MPI_COMM_WORLD, 5);
    }

    MPI_Gather(&process_stats, (int)sizeof(Stats), MPI_BYTE,
               all_stats, (int)sizeof(Stats), MPI_BYTE,
               0, MPI_COMM_WORLD);

    double elapsed = MPI_Wtime() - t0;
    double max_elapsed = 0.0;
    MPI_Reduce(&elapsed, &max_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        Stats global;
        stats_init(&global);
        for (int r = 0; r < size; ++r)
            merge_stats(&global, &all_stats[r]);
        print_stats(&global);
        print_timing(read_time, max_elapsed);
        free(all_stats);
        free(all);
    }

    free(local);
    free(counts);
    free(displs);
    MPI_Finalize();
    return 0;
}
