#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void quicksort(int x[], int first, int last);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "quicksort") == 0) {
        int x_buf[4096];
        scenario_parse_ints(scenario_find_arg(argc, names, values, "x"), x_buf, 4096);
        int first_val = atoi(scenario_find_arg(argc, names, values, "first"));
        int last_val = atoi(scenario_find_arg(argc, names, values, "last"));
        quicksort(x_buf, first_val, last_val);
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
