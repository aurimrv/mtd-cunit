#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern char get_line(char s[], int maxsize);
extern int addstr(char c, char outset[], int j[], int maxset);
extern char esc(char s[], int i[]);
extern void dodash(char delim, char src[], int i[], char dest[], int j[], int maxset);
extern char getccl(char arg[], int i[], char pat[], int j[]);
extern void stclose(char pat[], int j[], int lastj);
extern char in_set_2(char c);
extern char in_pat_set(char c);
extern int makepat(char arg[], int start, char delim, char pat[]);
extern int getpat(char arg[], char pat[]);
extern int makesub(char arg[], int from, char delim, char sub[]);
extern char getsub(char arg[], char sub[]);
extern char locate(char c, char pat[], int offset);
extern char omatch(char lin[], int i[], char pat[], int j);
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
    if (strcmp(call, "get_line") == 0) {
        char s_buf[8192];
        snprintf(s_buf, sizeof s_buf, "%s", scenario_find_arg(argc, names, values, "s"));
        int maxsize_val = atoi(scenario_find_arg(argc, names, values, "maxsize"));
        char result = get_line(s_buf, maxsize_val);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "addstr") == 0) {
        const char *c_raw = scenario_find_arg(argc, names, values, "c");
        char c_val = (c_raw[0] >= '0' && c_raw[0] <= '9')
            || c_raw[0] == '-' ? (char)atoi(c_raw) : c_raw[0];
        char outset_buf[8192];
        snprintf(outset_buf, sizeof outset_buf, "%s", scenario_find_arg(argc, names, values, "outset"));
        int j_buf[4096];
        int j_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "j"), j_buf, 4096);
        int maxset_val = atoi(scenario_find_arg(argc, names, values, "maxset"));
        int result = addstr(c_val, outset_buf, j_buf, maxset_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "esc") == 0) {
        char s_buf[8192];
        snprintf(s_buf, sizeof s_buf, "%s", scenario_find_arg(argc, names, values, "s"));
        int i_buf[4096];
        int i_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "i"), i_buf, 4096);
        char result = esc(s_buf, i_buf);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "dodash") == 0) {
        const char *delim_raw = scenario_find_arg(argc, names, values, "delim");
        char delim_val = (delim_raw[0] >= '0' && delim_raw[0] <= '9')
            || delim_raw[0] == '-' ? (char)atoi(delim_raw) : delim_raw[0];
        char src_buf[8192];
        snprintf(src_buf, sizeof src_buf, "%s", scenario_find_arg(argc, names, values, "src"));
        int i_buf[4096];
        int i_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "i"), i_buf, 4096);
        char dest_buf[8192];
        snprintf(dest_buf, sizeof dest_buf, "%s", scenario_find_arg(argc, names, values, "dest"));
        int j_buf[4096];
        int j_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "j"), j_buf, 4096);
        int maxset_val = atoi(scenario_find_arg(argc, names, values, "maxset"));
        dodash(delim_val, src_buf, i_buf, dest_buf, j_buf, maxset_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "getccl") == 0) {
        char arg_buf[8192];
        snprintf(arg_buf, sizeof arg_buf, "%s", scenario_find_arg(argc, names, values, "arg"));
        int i_buf[4096];
        int i_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "i"), i_buf, 4096);
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int j_buf[4096];
        int j_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "j"), j_buf, 4096);
        char result = getccl(arg_buf, i_buf, pat_buf, j_buf);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "stclose") == 0) {
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int j_buf[4096];
        int j_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "j"), j_buf, 4096);
        int lastj_val = atoi(scenario_find_arg(argc, names, values, "lastj"));
        stclose(pat_buf, j_buf, lastj_val);
        if (ret_sz > 0) {
            size_t used = 0;
            int i;
            ret[0] = '\0';
            for (i = 0; i < j_n && used + 1 < ret_sz; i++) {
                int wrote = snprintf(ret + used, ret_sz - used, "%s%d", i ? "," : "", j_buf[i]);
                if (wrote < 0) break;
                used += (size_t)wrote;
            }
        }
        return 0;
    }
    if (strcmp(call, "in_set_2") == 0) {
        const char *c_raw = scenario_find_arg(argc, names, values, "c");
        char c_val = (c_raw[0] >= '0' && c_raw[0] <= '9')
            || c_raw[0] == '-' ? (char)atoi(c_raw) : c_raw[0];
        char result = in_set_2(c_val);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "in_pat_set") == 0) {
        const char *c_raw = scenario_find_arg(argc, names, values, "c");
        char c_val = (c_raw[0] >= '0' && c_raw[0] <= '9')
            || c_raw[0] == '-' ? (char)atoi(c_raw) : c_raw[0];
        char result = in_pat_set(c_val);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "makepat") == 0) {
        char arg_buf[8192];
        snprintf(arg_buf, sizeof arg_buf, "%s", scenario_find_arg(argc, names, values, "arg"));
        int start_val = atoi(scenario_find_arg(argc, names, values, "start"));
        const char *delim_raw = scenario_find_arg(argc, names, values, "delim");
        char delim_val = (delim_raw[0] >= '0' && delim_raw[0] <= '9')
            || delim_raw[0] == '-' ? (char)atoi(delim_raw) : delim_raw[0];
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int result = makepat(arg_buf, start_val, delim_val, pat_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "getpat") == 0) {
        char arg_buf[8192];
        snprintf(arg_buf, sizeof arg_buf, "%s", scenario_find_arg(argc, names, values, "arg"));
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int result = getpat(arg_buf, pat_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "makesub") == 0) {
        char arg_buf[8192];
        snprintf(arg_buf, sizeof arg_buf, "%s", scenario_find_arg(argc, names, values, "arg"));
        int from_val = atoi(scenario_find_arg(argc, names, values, "from"));
        const char *delim_raw = scenario_find_arg(argc, names, values, "delim");
        char delim_val = (delim_raw[0] >= '0' && delim_raw[0] <= '9')
            || delim_raw[0] == '-' ? (char)atoi(delim_raw) : delim_raw[0];
        char sub_buf[8192];
        snprintf(sub_buf, sizeof sub_buf, "%s", scenario_find_arg(argc, names, values, "sub"));
        int result = makesub(arg_buf, from_val, delim_val, sub_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "getsub") == 0) {
        char arg_buf[8192];
        snprintf(arg_buf, sizeof arg_buf, "%s", scenario_find_arg(argc, names, values, "arg"));
        char sub_buf[8192];
        snprintf(sub_buf, sizeof sub_buf, "%s", scenario_find_arg(argc, names, values, "sub"));
        char result = getsub(arg_buf, sub_buf);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "locate") == 0) {
        const char *c_raw = scenario_find_arg(argc, names, values, "c");
        char c_val = (c_raw[0] >= '0' && c_raw[0] <= '9')
            || c_raw[0] == '-' ? (char)atoi(c_raw) : c_raw[0];
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int offset_val = atoi(scenario_find_arg(argc, names, values, "offset"));
        char result = locate(c_val, pat_buf, offset_val);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "omatch") == 0) {
        char lin_buf[8192];
        snprintf(lin_buf, sizeof lin_buf, "%s", scenario_find_arg(argc, names, values, "lin"));
        int i_buf[4096];
        int i_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "i"), i_buf, 4096);
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        char result = omatch(lin_buf, i_buf, pat_buf, j_val);
        if (result >= 32 && result < 127)
            snprintf(ret, ret_sz, "%c", result);
        else
            snprintf(ret, ret_sz, "%d", (int)(unsigned char)result);
        return 0;
    }
    if (strcmp(call, "patsize") == 0) {
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int n_val = atoi(scenario_find_arg(argc, names, values, "n"));
        int result = patsize(pat_buf, n_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "amatch") == 0) {
        char lin_buf[8192];
        snprintf(lin_buf, sizeof lin_buf, "%s", scenario_find_arg(argc, names, values, "lin"));
        int offset_val = atoi(scenario_find_arg(argc, names, values, "offset"));
        char pat_buf[8192];
        snprintf(pat_buf, sizeof pat_buf, "%s", scenario_find_arg(argc, names, values, "pat"));
        int j_val = atoi(scenario_find_arg(argc, names, values, "j"));
        int result = amatch(lin_buf, offset_val, pat_buf, j_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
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
