#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void checkIt(int a, int b, int c);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "checkIt") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        int c_val = atoi(scenario_find_arg(argc, names, values, "c"));
        checkIt(a_val, b_val, c_val);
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
