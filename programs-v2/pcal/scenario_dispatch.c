#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void byebye(char fmt[], ...);
extern void getmmddyy(int month[], int day[], int year[]);
extern int isleapyear(int year);
extern int jan1(int year);
extern int dayofweek(int month, int day, int year);
extern void genweek(int week[], int weeknum, int startday, int daysinweek, int numdays);
extern void genmonth(int month, int year);
extern void dispatch(int argc, char argv[]);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "byebye") == 0) {
        char fmt_buf[8192];
        const char *fmt_raw = scenario_find_arg(argc, names, values, "fmt");
        if (fmt_raw[0] == '\0') {
            byebye(NULL);
        } else {
            snprintf(fmt_buf, sizeof fmt_buf, "%s", fmt_raw);
            if (strchr(fmt_buf, '%') != NULL)
                byebye("%s", fmt_buf);
            else
                byebye(fmt_buf);
        }
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "getmmddyy") == 0) {
        int month_buf[4096];
        int month_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "month"), month_buf, 4096);
        int day_buf[4096];
        int day_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "day"), day_buf, 4096);
        int year_buf[4096];
        int year_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "year"), year_buf, 4096);
        getmmddyy(month_buf, day_buf, year_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "isleapyear") == 0) {
        int year_val = atoi(scenario_find_arg(argc, names, values, "year"));
        int result = isleapyear(year_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "jan1") == 0) {
        int year_val = atoi(scenario_find_arg(argc, names, values, "year"));
        int result = jan1(year_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "dayofweek") == 0) {
        int month_val = atoi(scenario_find_arg(argc, names, values, "month"));
        int day_val = atoi(scenario_find_arg(argc, names, values, "day"));
        int year_val = atoi(scenario_find_arg(argc, names, values, "year"));
        int result = dayofweek(month_val, day_val, year_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "genweek") == 0) {
        int week_buf[4096];
        int week_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "week"), week_buf, 4096);
        int weeknum_val = atoi(scenario_find_arg(argc, names, values, "weeknum"));
        int startday_val = atoi(scenario_find_arg(argc, names, values, "startday"));
        int daysinweek_val = atoi(scenario_find_arg(argc, names, values, "daysinweek"));
        int numdays_val = atoi(scenario_find_arg(argc, names, values, "numdays"));
        genweek(week_buf, weeknum_val, startday_val, daysinweek_val, numdays_val);
        if (ret_sz > 0) {
            size_t used = 0;
            int i;
            ret[0] = '\0';
            for (i = 0; i < week_n && used + 1 < ret_sz; i++) {
                int wrote = snprintf(ret + used, ret_sz - used, "%s%d", i ? "," : "", week_buf[i]);
                if (wrote < 0) break;
                used += (size_t)wrote;
            }
        }
        return 0;
    }
    if (strcmp(call, "genmonth") == 0) {
        int month_val = atoi(scenario_find_arg(argc, names, values, "month"));
        int year_val = atoi(scenario_find_arg(argc, names, values, "year"));
        genmonth(month_val, year_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "dispatch") == 0) {
        int argc_val = atoi(scenario_find_arg(argc, names, values, "argc"));
        char argv_buf[8192];
        snprintf(argv_buf, sizeof argv_buf, "%s", scenario_find_arg(argc, names, values, "argv"));
        dispatch(argc_val, argv_buf);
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
