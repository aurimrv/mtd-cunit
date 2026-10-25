#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void dispatch(void);
extern int get_command(int command[], int prio[], float ratio[]);
extern void exit_here(int status);
extern int new_job(int prio);
extern int upgrade_prio(int prio, float ratio);
extern int block(void);
extern int unblock(float ratio);
extern int quantum_expire(void);
extern int finish(void);
extern int flush(void);
extern int reschedule(int prio);
extern int schedule(int command, int prio, float ratio);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "dispatch") == 0) {
        dispatch();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "get_command") == 0) {
        int command_buf[4096];
        int command_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "command"), command_buf, 4096);
        int prio_buf[4096];
        int prio_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "prio"), prio_buf, 4096);
        float ratio_buf[4096];
        int ratio_n = scenario_parse_floats(scenario_find_arg(argc, names, values, "ratio"), ratio_buf, 4096);
        int result = get_command(command_buf, prio_buf, ratio_buf);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "exit_here") == 0) {
        int status_val = atoi(scenario_find_arg(argc, names, values, "status"));
        exit_here(status_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "new_job") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        int result = new_job(prio_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "upgrade_prio") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        float ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        int result = upgrade_prio(prio_val, ratio_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "block") == 0) {
        int result = block();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "unblock") == 0) {
        float ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        int result = unblock(ratio_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "quantum_expire") == 0) {
        int result = quantum_expire();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "finish") == 0) {
        int result = finish();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "flush") == 0) {
        int result = flush();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "reschedule") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        int result = reschedule(prio_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "schedule") == 0) {
        int command_val = atoi(scenario_find_arg(argc, names, values, "command"));
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        float ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        int result = schedule(command_val, prio_val, ratio_val);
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
