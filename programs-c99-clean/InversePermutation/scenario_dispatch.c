#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void invert(int a[], int N);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "invert") == 0) {
        int a_buf[4096];
        int a_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "a"), a_buf, 4096);
        int N_val = atoi(scenario_find_arg(argc, names, values, "N"));
        invert(a_buf, N_val);
        if (ret_sz > 0) {
            size_t used = 0;
            int i;
            ret[0] = '\0';
            for (i = 0; i < a_n && used + 1 < ret_sz; i++) {
                int wrote = snprintf(ret + used, ret_sz - used, "%s%d", i ? "," : "", a_buf[i]);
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
