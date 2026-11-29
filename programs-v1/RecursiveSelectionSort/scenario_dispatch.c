#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void sort(double list[], int low, int high);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "sort") == 0) {
        double list_buf[4096];
        int list_n = scenario_parse_doubles(scenario_find_arg(argc, names, values, "list"), list_buf, 4096);
        int low_val = atoi(scenario_find_arg(argc, names, values, "low"));
        int high_val = atoi(scenario_find_arg(argc, names, values, "high"));
        sort(list_buf, low_val, high_val);
        if (ret_sz > 0) {
            size_t used = 0;
            int i;
            ret[0] = '\0';
            for (i = 0; i < list_n && used + 1 < ret_sz; i++) {
                int wrote = snprintf(ret + used, ret_sz - used, "%s%.17g", i ? "," : "", list_buf[i]);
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
