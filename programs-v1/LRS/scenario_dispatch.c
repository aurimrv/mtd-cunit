#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern int minn(int a, int b);
extern void sort(char a[], int sum);
extern char * substr(char str[], int star, int len);
extern char * lcp(char s[], char t[]);
extern char * LRS(char s[]);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "minn") == 0) {
        int a_val = atoi(scenario_find_arg(argc, names, values, "a"));
        int b_val = atoi(scenario_find_arg(argc, names, values, "b"));
        int result = minn(a_val, b_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "sort") == 0) {
        char a_buf[8192];
        snprintf(a_buf, sizeof a_buf, "%s", scenario_find_arg(argc, names, values, "a"));
        int sum_val = atoi(scenario_find_arg(argc, names, values, "sum"));
        sort(a_buf, sum_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "substr") == 0) {
        char str_buf[8192];
        snprintf(str_buf, sizeof str_buf, "%s", scenario_find_arg(argc, names, values, "str"));
        int star_val = atoi(scenario_find_arg(argc, names, values, "star"));
        int len_val = atoi(scenario_find_arg(argc, names, values, "len"));
        char * result = substr(str_buf, star_val, len_val);
        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");
        return 0;
    }
    if (strcmp(call, "lcp") == 0) {
        char s_buf[8192];
        snprintf(s_buf, sizeof s_buf, "%s", scenario_find_arg(argc, names, values, "s"));
        char t_buf[8192];
        snprintf(t_buf, sizeof t_buf, "%s", scenario_find_arg(argc, names, values, "t"));
        char * result = lcp(s_buf, t_buf);
        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");
        return 0;
    }
    if (strcmp(call, "LRS") == 0) {
        char s_buf[8192];
        snprintf(s_buf, sizeof s_buf, "%s", scenario_find_arg(argc, names, values, "s"));
        char * result = LRS(s_buf);
        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
