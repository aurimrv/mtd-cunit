#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int minn(int a, int b);
extern void sort(char a[], int sum);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "minn") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        long result = minn(a_val, b_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "sort") == 0) {
        char a_buf[8192];
        snprintf(a_buf, sizeof a_buf, "%s", scenario_find_arg(argc, names, values, "a"));
        int sum_val = atoi(scenario_find_arg(argc, names, values, "sum"));
        sort(a_buf, sum_val);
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
