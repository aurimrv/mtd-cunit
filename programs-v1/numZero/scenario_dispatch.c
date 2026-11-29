#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int numZero(int arr[], int size);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "numZero") == 0) {
        int arr_buf[4096];
        int arr_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "arr"), arr_buf, 4096);
        int size_val = atoi(scenario_find_arg(argc, names, values, "size"));
        int result = numZero(arr_buf, size_val);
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
