#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>

#define SUBJECTS 5
#define TOP_K 10

typedef struct {
    long long roll;
    int mark[SUBJECTS];
} Student;

typedef struct {
    long long roll;
    int subject;       /* 0..4 */
    int mark;
} Extreme;

typedef struct {
    long long roll;
    long long total;
} TopEntry;

typedef struct {
    long long students;
    long long mark_sum[SUBJECTS];
    long long passed_subject[SUBJECTS];
    long long overall_pass;
    long long overall_fail;
    long long total_mark_sum;
    Extreme highest;
    Extreme lowest;
    TopEntry top[TOP_K];
    int top_count;
} Stats;

extern const char *SUBJECT_NAMES[SUBJECTS];

int read_students_csv(const char *path, Student **out, long long *count);
void stats_init(Stats *s);
void analyze_range(const Student *students, long long n, Stats *out);
void merge_stats(Stats *dst, const Stats *src);
void print_stats(const Stats *s);
void print_timing(double read_seconds, double analysis_seconds);
int compare_top(const void *a, const void *b);
void top_insert(Stats *s, long long roll, long long total);

#endif
