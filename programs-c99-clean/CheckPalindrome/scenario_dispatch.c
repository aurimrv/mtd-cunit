#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int isPalindrome(char s[]);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "isPalindrome") == 0) {
        char s_buf[8192];
        snprintf(s_buf, sizeof s_buf, "%s", scenario_find_arg(argc, names, values, "s"));
        int result = isPalindrome(s_buf);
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
