#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void stclose(char pat[], int j[], int lastj);
extern int getpat(char arg[], char pat[]);
extern int patsize(char pat[], int n);
extern int amatch(char lin[], int offset, char pat[], int j);
extern void putsub(char lin[], int s1, int s2, char sub[]);
extern void subline(char lin[], char pat[], char sub[]);
extern void change(char pat[], char sub[]);
extern void Caseerror(int n);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "stclose") == 0) {
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int j_buf[4096];
        scenario_parse_ints(scenario_find_arg(argc, names, values, "j"), j_buf, 4096);
        int lastj_val = atoi(scenario_find_arg(argc, names, values, "lastj"));
        stclose(pat_buf, j_buf, lastj_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "getpat") == 0) {
        char arg_buf[8192];
        snprintf(arg_buf, sizeof arg_buf, "%s", scenario_find_arg(argc, names, values, "arg"));
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        long result = getpat(arg_buf, pat_buf);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "patsize") == 0) {
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int n_val = atoi(scenario_find_arg(argc, names, values, "n"));
        long result = patsize(pat_buf, n_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "amatch") == 0) {
        char lin_buf[8192];
        snprintf(lin_buf, sizeof lin_buf, "%s", scenario_find_arg(argc, names, values, "lin"));
        int offset_val = atoi(scenario_find_arg(argc, names, values, "offset"));
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        long result = amatch(lin_buf, offset_val, pat_buf, j_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "putsub") == 0) {
        char lin_buf[8192];
        snprintf(lin_buf, sizeof lin_buf, "%s", scenario_find_arg(argc, names, values, "lin"));
        int s1_val = atoi(scenario_find_arg(argc, names, values, "s1"));
        int s2_val = atoi(scenario_find_arg(argc, names, values, "s2"));
        char sub_buf[8192];
        snprintf(sub_buf, sizeof sub_buf, "%s", scenario_find_arg(argc, names, values, "sub"));
        putsub(lin_buf, s1_val, s2_val, sub_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "subline") == 0) {
        char lin_buf[8192];
        snprintf(lin_buf, sizeof lin_buf, "%s", scenario_find_arg(argc, names, values, "lin"));
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        char sub_buf[8192];
        snprintf(sub_buf, sizeof sub_buf, "%s", scenario_find_arg(argc, names, values, "sub"));
        subline(lin_buf, pat_buf, sub_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "change") == 0) {
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        char sub_buf[8192];
        snprintf(sub_buf, sizeof sub_buf, "%s", scenario_find_arg(argc, names, values, "sub"));
        change(pat_buf, sub_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "Caseerror") == 0) {
        int n_val = atoi(scenario_find_arg(argc, names, values, "n"));
        Caseerror(n_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    (void)argc;
    (void)names;
    (void)values;
    (void)ret;
    (void)ret_sz;
    return 1;
}
