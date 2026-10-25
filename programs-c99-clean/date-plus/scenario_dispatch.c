#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int incrdate(int argc, char argv[]);
extern void missing(void);
extern int printdate(int argc, char argv[]);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "incrdate") == 0) {
        int argc_val = atoi(scenario_find_arg(argc, names, values, "argc"));
        char argv_buf[8192];
        snprintf(argv_buf, sizeof argv_buf, "%s", scenario_find_arg(argc, names, values, "argv"));
        int result = incrdate(argc_val, argv_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "missing") == 0) {
        missing();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "printdate") == 0) {
        int argc_val = atoi(scenario_find_arg(argc, names, values, "argc"));
        char argv_buf[8192];
        snprintf(argv_buf, sizeof argv_buf, "%s", scenario_find_arg(argc, names, values, "argv"));
        int result = printdate(argc_val, argv_buf);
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
