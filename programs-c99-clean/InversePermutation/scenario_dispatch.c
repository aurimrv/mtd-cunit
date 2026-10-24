#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
        scenario_parse_ints(scenario_find_arg(argc, names, values, "a"), a_buf, 4096);
        int N_val = atoi(scenario_find_arg(argc, names, values, "N"));
        invert(a_buf, N_val);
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
