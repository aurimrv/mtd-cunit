#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int cal(int month1, int day1, int month2, int day2, int year);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "cal") == 0) {
        int month1_val = atoi(scenario_find_arg(argc, names, values, "month1"));
        int day1_val = atoi(scenario_find_arg(argc, names, values, "day1"));
        int month2_val = atoi(scenario_find_arg(argc, names, values, "month2"));
        int day2_val = atoi(scenario_find_arg(argc, names, values, "day2"));
        int year_val = atoi(scenario_find_arg(argc, names, values, "year"));
        int result = cal(month1_val, day1_val, month2_val, day2_val, year_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
