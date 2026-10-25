#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern double phi01(double x);
extern double phi(double x, double mu, double sigma);
extern double Phi201(double z);
extern double Phi2(double z, double mu, double sigma);
extern double PhiInverse02(double y, double delta, double lo, double hi);
extern double PhiInverse(double y);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "phi01") == 0) {
        double x_val = atof(scenario_find_arg(argc, names, values, "x"));
        double result = phi01(x_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "phi") == 0) {
        double x_val = atof(scenario_find_arg(argc, names, values, "x"));
        double mu_val = atof(scenario_find_arg(argc, names, values, "mu"));
        double sigma_val = atof(scenario_find_arg(argc, names, values, "sigma"));
        double result = phi(x_val, mu_val, sigma_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "Phi201") == 0) {
        double z_val = atof(scenario_find_arg(argc, names, values, "z"));
        double result = Phi201(z_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "Phi2") == 0) {
        double z_val = atof(scenario_find_arg(argc, names, values, "z"));
        double mu_val = atof(scenario_find_arg(argc, names, values, "mu"));
        double sigma_val = atof(scenario_find_arg(argc, names, values, "sigma"));
        double result = Phi2(z_val, mu_val, sigma_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "PhiInverse02") == 0) {
        double y_val = atof(scenario_find_arg(argc, names, values, "y"));
        double delta_val = atof(scenario_find_arg(argc, names, values, "delta"));
        double lo_val = atof(scenario_find_arg(argc, names, values, "lo"));
        double hi_val = atof(scenario_find_arg(argc, names, values, "hi"));
        double result = PhiInverse02(y_val, delta_val, lo_val, hi_val);
        snprintf(ret, ret_sz, "%.17g", result);
        return 0;
    }
    if (strcmp(call, "PhiInverse") == 0) {
        double y_val = atof(scenario_find_arg(argc, names, values, "y"));
        double result = PhiInverse(y_val);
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
