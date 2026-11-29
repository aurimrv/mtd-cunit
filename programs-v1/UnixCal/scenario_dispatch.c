#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void dispatch(int argc, char argv[]);
extern void pstr(char str[], int n);
extern void cal(int m, int y, char p[], int w);
extern int jan1(int yr);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "dispatch") == 0) {
        int argc_val = atoi(scenario_find_arg(argc, names, values, "argc"));
        char argv_buf[8192];
        snprintf(argv_buf, sizeof argv_buf, "%s", scenario_find_arg(argc, names, values, "argv"));
        dispatch(argc_val, argv_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "pstr") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int n_val = atoi(scenario_find_arg(argc, names, values, "n"));
        pstr(str_buf, n_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "cal") == 0) {
        int m_val = atoi(scenario_find_arg(argc, names, values, "m"));
        int y_val = atoi(scenario_find_arg(argc, names, values, "y"));
        char p_buf[8192];
        snprintf(p_buf, sizeof p_buf, "%s", scenario_find_arg(argc, names, values, "p"));
        int w_val = atoi(scenario_find_arg(argc, names, values, "w"));
        cal(m_val, y_val, p_buf, w_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "jan1") == 0) {
        int yr_val = atoi(scenario_find_arg(argc, names, values, "yr"));
        int result = jan1(yr_val);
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
