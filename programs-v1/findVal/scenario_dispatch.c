#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int findVal(int numbers[], int length, int val);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "findVal") == 0) {
        int numbers_buf[4096];
        int numbers_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "numbers"), numbers_buf, 4096);
        int length_val = atoi(scenario_find_arg(argc, names, values, "length"));
        int val_val = atoi(scenario_find_arg(argc, names, values, "val"));
        int result = findVal(numbers_buf, length_val, val_val);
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
