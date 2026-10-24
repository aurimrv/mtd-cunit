#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int get_actual_token(char token_str[], int token_ind);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "get_actual_token") == 0) {
        char token_str_buf[8192];
        snprintf(token_str_buf, sizeof token_str_buf, "%s", scenario_find_arg(argc, names, values, "token_str"));
        int token_ind_val = atoi(scenario_find_arg(argc, names, values, "token_ind"));
        long result = get_actual_token(token_str_buf, token_ind_val);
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
