#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int pat(char subject[], int subjectLen, char pattern[], int patternLen);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "pat") == 0) {
        char subject_buf[8192];
        snprintf(subject_buf, sizeof subject_buf, "%s", scenario_find_arg(argc, names, values, "subject"));
        int subjectLen_val = atoi(scenario_find_arg(argc, names, values, "subjectLen"));
        char pattern_buf[8192];
        snprintf(pattern_buf, sizeof pattern_buf, "%s", scenario_find_arg(argc, names, values, "pattern"));
        int patternLen_val = atoi(scenario_find_arg(argc, names, values, "patternLen"));
        int result = pat(subject_buf, subjectLen_val, pattern_buf, patternLen_val);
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
