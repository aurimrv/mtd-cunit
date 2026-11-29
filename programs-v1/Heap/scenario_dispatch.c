#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int less01(char pq[], int i, int j);
extern void exch(char pq[], int i, int j);
extern int less02(char v[], char w[]);
extern void sink(char pq[], int k, int N);
extern void sort(char pq[], int length);
extern int isSorted(char a[], int length);
extern void show(char a[], int length);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "less01") == 0) {
        char pq_buf[8192];
        snprintf(pq_buf, sizeof pq_buf, "%s", scenario_find_arg(argc, names, values, "pq"));
        int i_val = atoi(scenario_find_arg(argc, names, values, "i"));
        int j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        int result = less01(pq_buf, i_val, j_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "exch") == 0) {
        char pq_buf[8192];
        snprintf(pq_buf, sizeof pq_buf, "%s", scenario_find_arg(argc, names, values, "pq"));
        int i_val = atoi(scenario_find_arg(argc, names, values, "i"));
        int j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        exch(pq_buf, i_val, j_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "less02") == 0) {
        char v_buf[8192];
        snprintf(v_buf, sizeof v_buf, "%s", scenario_find_arg(argc, names, values, "v"));
        char w_buf[8192];
        snprintf(w_buf, sizeof w_buf, "%s", scenario_find_arg(argc, names, values, "w"));
        int result = less02(v_buf, w_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "sink") == 0) {
        char pq_buf[8192];
        snprintf(pq_buf, sizeof pq_buf, "%s", scenario_find_arg(argc, names, values, "pq"));
        int k_val = atoi(scenario_find_arg(argc, names, values, "k"));
        int N_val = atoi(scenario_find_arg(argc, names, values, "N"));
        sink(pq_buf, k_val, N_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "sort") == 0) {
        char pq_buf[8192];
        snprintf(pq_buf, sizeof pq_buf, "%s", scenario_find_arg(argc, names, values, "pq"));
        int length_val = atoi(scenario_find_arg(argc, names, values, "length"));
        sort(pq_buf, length_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "isSorted") == 0) {
        char a_buf[8192];
        snprintf(a_buf, sizeof a_buf, "%s", scenario_find_arg(argc, names, values, "a"));
        int length_val = atoi(scenario_find_arg(argc, names, values, "length"));
        int result = isSorted(a_buf, length_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "show") == 0) {
        char a_buf[8192];
        snprintf(a_buf, sizeof a_buf, "%s", scenario_find_arg(argc, names, values, "a"));
        int length_val = atoi(scenario_find_arg(argc, names, values, "length"));
        show(a_buf, length_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
