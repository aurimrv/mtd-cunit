#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int isDivisible(int i, int j);
extern void printPrimes(int n);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "isDivisible") == 0) {
        int i_val = atoi(scenario_find_arg(argc, names, values, "i"));
        int j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        int result = isDivisible(i_val, j_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "printPrimes") == 0) {
        int n_val = atoi(scenario_find_arg(argc, names, values, "n"));
        printPrimes(n_val);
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
