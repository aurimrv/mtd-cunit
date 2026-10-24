#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int countPositive(int x[], int length);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "countPositive") == 0) {
        int x_buf[4096];
        scenario_parse_ints(scenario_find_arg(argc, names, values, "x"), x_buf, 4096);
        int length_val = atoi(scenario_find_arg(argc, names, values, "length"));
        long result = countPositive(x_buf, length_val);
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
