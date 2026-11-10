#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern long jday(int mon, int day, int year);
extern int * jdate(long j);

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
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "jdate") == 0) {
        long j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        int * result = jdate(j_val);
        if (result == NULL) {
            snprintf(ret, ret_sz, "null");
        } else if (ret_sz > 0) {
            size_t used = 0;
            int i;
            ret[0] = '\0';
            for (i = 0; i < 4 && used + 1 < ret_sz; i++) {
                int wrote = snprintf(ret + used, ret_sz - used, "%s%d", i ? "," : "", result[i]);
                if (wrote < 0) break;
                used += (size_t)wrote;
            }
        }
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
