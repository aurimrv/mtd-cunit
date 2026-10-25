#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int dispatch(void);
extern double LGamma(double x);
extern double gser(double a, double x);
extern double gcf(double a, double x);
extern double QGamma(double a, double x);
extern double QChiSq(double chisq, int df);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "dispatch") == 0) {
        int result = dispatch();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "LGamma") == 0) {
        double x_val = atof(scenario_find_arg(argc, names, values, "x"));
        double result = LGamma(x_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "gser") == 0) {
        double a_val = atof(scenario_find_arg(argc, names, values, "a"));
        double x_val = atof(scenario_find_arg(argc, names, values, "x"));
        double result = gser(a_val, x_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "gcf") == 0) {
        double a_val = atof(scenario_find_arg(argc, names, values, "a"));
        double x_val = atof(scenario_find_arg(argc, names, values, "x"));
        double result = gcf(a_val, x_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "QGamma") == 0) {
        double a_val = atof(scenario_find_arg(argc, names, values, "a"));
        double x_val = atof(scenario_find_arg(argc, names, values, "x"));
        double result = QGamma(a_val, x_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "QChiSq") == 0) {
        double chisq_val = atof(scenario_find_arg(argc, names, values, "chisq"));
        int df_val = atoi(scenario_find_arg(argc, names, values, "df"));
        double result = QChiSq(chisq_val, df_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
