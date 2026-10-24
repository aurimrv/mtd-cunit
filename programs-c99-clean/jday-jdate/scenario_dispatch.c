#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern long jday(int mon, int day, int year);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "jday") == 0) {
        int mon_val = atoi(scenario_find_arg(argc, names, values, "mon"));
        int day_val = atoi(scenario_find_arg(argc, names, values, "day"));
        int year_val = atoi(scenario_find_arg(argc, names, values, "year"));
        long result = jday(mon_val, day_val, year_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
