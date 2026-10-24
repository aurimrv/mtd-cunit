#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int FnNegate(int a);
extern int FnMinus(int a, int b);
extern int DifferentSigns(int a, int b);
extern int abss(int a);
extern int FnTimes(int a, int b);
extern int DefineAndRoundFraction(int a, int b);
extern int FnDivide(int a, int b);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "FnNegate") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        long result = FnNegate(a_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "FnMinus") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        long result = FnMinus(a_val, b_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "DifferentSigns") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        long result = DifferentSigns(a_val, b_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "abss") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        long result = abss(a_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "FnTimes") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        long result = FnTimes(a_val, b_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "DefineAndRoundFraction") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        long result = DefineAndRoundFraction(a_val, b_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "FnDivide") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        long result = FnDivide(a_val, b_val);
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
