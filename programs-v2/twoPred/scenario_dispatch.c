#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern char twoPred(int x, int y);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "twoPred") == 0) {
        int x_val = atoi(scenario_find_arg(argc, names, values, "x"));
        int y_val = atoi(scenario_find_arg(argc, names, values, "y"));
        char result = twoPred(x_val, y_val);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
