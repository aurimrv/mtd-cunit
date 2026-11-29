#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int sum(int x[], int size);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "sum") == 0) {
        int x_buf[4096];
        int x_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "x"), x_buf, 4096);
        int size_val = atoi(scenario_find_arg(argc, names, values, "size"));
        int result = sum(x_buf, size_val);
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
