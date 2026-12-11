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

    Stats result;
    t0 = omp_get_wtime();
    analyze_range(students, n, &result);
    double analysis_time = omp_get_wtime() - t0;

    print_stats(&result);
    print_timing(read_time, analysis_time);
    free(students);
    return 0;
}
