#define _POSIX_C_SOURCE 200809L
#include "common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <sys/types.h>

const char *SUBJECT_NAMES[SUBJECTS] = {
    "Mathematics", "Physics", "Programming",
    "Data Structures", "English"
};

int read_students_csv(const char *path, Student **out, long long *count)
{
    FILE *fp = fopen(path, "r");
    if (!fp) {
        perror(path);
        return -1;
    }

    char *line = NULL;
    size_t cap = 0;
    ssize_t len = getline(&line, &cap, fp);
    if (len < 0) {
        fprintf(stderr, "CSV file is empty: %s\n", path);
        fclose(fp);
        free(line);
        return -1;
    }

    long long capacity = 1024;
    long long used = 0;
    Student *arr = malloc((size_t)capacity * sizeof(Student));
    if (!arr) {
        perror("malloc");
        fclose(fp);
        free(line);
        return -1;
    }

    while ((len = getline(&line, &cap, fp)) >= 0) {
        if (len == 0 || line[0] == '\n' || line[0] == '\r')
            continue;

        char *save = NULL;
        char *tok = strtok_r(line, ",\r\n", &save);
        if (!tok) continue;

        Student st;
        char *end = NULL;
        st.roll = strtoll(tok, &end, 10);
        if (end == tok) {
            fprintf(stderr, "Invalid roll number in CSV row %lld\n", used + 2);
            free(arr); free(line); fclose(fp);
            return -1;
        }

        int valid = 1;
        for (int j = 0; j < SUBJECTS; ++j) {
            tok = strtok_r(NULL, ",\r\n", &save);
            if (!tok) { valid = 0; break; }
            long v = strtol(tok, &end, 10);
            if (end == tok || v < 0 || v > 100) { valid = 0; break; }
            st.mark[j] = (int)v;
        }
        if (!valid || strtok_r(NULL, ",\r\n", &save) != NULL) {
            fprintf(stderr, "Invalid CSV row %lld (expected roll + 5 marks)\n", used + 2);
            free(arr); free(line); fclose(fp);
            return -1;
        }

        if (used == capacity) {
            capacity *= 2;
            Student *tmp = realloc(arr, (size_t)capacity * sizeof(Student));
            if (!tmp) {
                perror("realloc");
                free(arr); free(line); fclose(fp);
                return -1;
            }
            arr = tmp;
        }
        arr[used++] = st;
    }

    free(line);
    fclose(fp);
    *out = arr;
    *count = used;
    return 0;
}

void stats_init(Stats *s)
{
    memset(s, 0, sizeof(*s));
    s->highest.mark = -1;
    s->highest.roll = LLONG_MAX;
    s->highest.subject = INT_MAX;
    s->lowest.mark = INT_MAX;
    s->lowest.roll = LLONG_MAX;
    s->lowest.subject = INT_MAX;
}

static int is_better_high(const Extreme *a, const Extreme *b)
{
    if (a->mark != b->mark) return a->mark > b->mark;
    if (a->roll != b->roll) return a->roll < b->roll;
    return a->subject < b->subject;
}

static int is_better_low(const Extreme *a, const Extreme *b)
{
    if (a->mark != b->mark) return a->mark < b->mark;
    if (a->roll != b->roll) return a->roll < b->roll;
    return a->subject < b->subject;
}

int compare_top(const void *pa, const void *pb)
{
    const TopEntry *a = pa, *b = pb;
    if (a->total != b->total) return a->total > b->total ? -1 : 1;
    if (a->roll != b->roll) return a->roll < b->roll ? -1 : 1;
    return 0;
}

void top_insert(Stats *s, long long roll, long long total)
{
    TopEntry candidate = { roll, total };
    int pos = 0;
    while (pos < s->top_count && compare_top(&s->top[pos], &candidate) <= 0)
        ++pos;

    if (pos >= TOP_K) return;

    int new_count = s->top_count < TOP_K ? s->top_count + 1 : TOP_K;
    for (int i = new_count - 1; i > pos; --i)
        s->top[i] = s->top[i - 1];
    s->top[pos] = candidate;
    s->top_count = new_count;
}

void analyze_range(const Student *students, long long n, Stats *out)
{
    stats_init(out);
    for (long long i = 0; i < n; ++i) {
        const Student *st = &students[i];
        int all_pass = 1;
        long long total = 0;

        out->students++;
        for (int j = 0; j < SUBJECTS; ++j) {
            int m = st->mark[j];
            total += m;
            out->mark_sum[j] += m;
            if (m >= 50) out->passed_subject[j]++;
            else all_pass = 0;

            Extreme e = { st->roll, j, m };
            if (is_better_high(&e, &out->highest)) out->highest = e;
            if (is_better_low(&e, &out->lowest)) out->lowest = e;
        }

        out->total_mark_sum += total;
        if (all_pass) out->overall_pass++;
        else out->overall_fail++;
        top_insert(out, st->roll, total);
    }
}

void merge_stats(Stats *dst, const Stats *src)
{
    dst->students += src->students;
    dst->overall_pass += src->overall_pass;
    dst->overall_fail += src->overall_fail;
    dst->total_mark_sum += src->total_mark_sum;

    for (int j = 0; j < SUBJECTS; ++j) {
        dst->mark_sum[j] += src->mark_sum[j];
        dst->passed_subject[j] += src->passed_subject[j];
    }

    if (is_better_high(&src->highest, &dst->highest))
        dst->highest = src->highest;
    if (is_better_low(&src->lowest, &dst->lowest))
        dst->lowest = src->lowest;

    for (int i = 0; i < src->top_count; ++i)
        top_insert(dst, src->top[i].roll, src->top[i].total);
}

void print_stats(const Stats *s)
{
    if (s->students == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("Total students: %lld\n", s->students);
    printf("Overall average: %.4f\n",
           (double)s->total_mark_sum / (double)(s->students * SUBJECTS));

    printf("Highest mark: %d, Roll: %lld, Subject: %s\n",
           s->highest.mark, s->highest.roll,
           SUBJECT_NAMES[s->highest.subject]);
    printf("Lowest mark: %d, Roll: %lld, Subject: %s\n",
           s->lowest.mark, s->lowest.roll,
           SUBJECT_NAMES[s->lowest.subject]);

    printf("Overall passed: %lld\n", s->overall_pass);
    printf("Overall failed: %lld\n", s->overall_fail);

    printf("Subject averages:\n");
    for (int j = 0; j < SUBJECTS; ++j)
        printf("  %s: %.4f\n", SUBJECT_NAMES[j],
               (double)s->mark_sum[j] / (double)s->students);

    printf("Subject pass rates:\n");
    for (int j = 0; j < SUBJECTS; ++j)
        printf("  %s: %.2f%%\n", SUBJECT_NAMES[j],
               100.0 * (double)s->passed_subject[j] / (double)s->students);

    printf("Top 10 students (total out of 500):\n");
    for (int i = 0; i < s->top_count; ++i)
        printf("  %2d. Roll: %lld, Total: %lld\n",
               i + 1, s->top[i].roll, s->top[i].total);
}

void print_timing(double read_seconds, double analysis_seconds)
{
    printf("Read time: %.6f seconds\n", read_seconds);
    printf("Analysis time: %.6f seconds\n", analysis_seconds);
}
