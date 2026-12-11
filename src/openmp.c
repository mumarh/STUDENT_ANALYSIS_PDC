#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s input.csv\n", argv[0]);
        return 1;
    }

    Student *students = NULL;
    long long n = 0;
    double t0 = omp_get_wtime();
    if (read_students_csv(argv[1], &students, &n) != 0) return 1;
    double read_time = omp_get_wtime() - t0;

    Stats global;
    stats_init(&global);
    t0 = omp_get_wtime();

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int nt = omp_get_num_threads();
        long long begin = (n * tid) / nt;
        long long end = (n * (tid + 1)) / nt;

        Stats local;
        analyze_range(students + begin, end - begin, &local);

        #pragma omp critical
        merge_stats(&global, &local);
    }

    double analysis_time = omp_get_wtime() - t0;
    print_stats(&global);
    print_timing(read_time, analysis_time);
    free(students);
    return 0;
}
