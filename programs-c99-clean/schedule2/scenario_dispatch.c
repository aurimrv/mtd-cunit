#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void dispatch(void);
extern void exit_here(int status);
extern int new_job(int prio);
extern int upgrade_prio(int prio, double ratio);
extern int block(void);
extern int unblock(double ratio);
extern int quantum_expire(void);
extern int finish(void);
extern int flush(void);
extern int schedule(int command, int prio, double ratio);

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
    if (strcmp(call, "exit_here") == 0) {
        int status_val = atoi(scenario_find_arg(argc, names, values, "status"));
        exit_here(status_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "new_job") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        long result = new_job(prio_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "upgrade_prio") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        double ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        long result = upgrade_prio(prio_val, ratio_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "block") == 0) {
        long result = block();
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "unblock") == 0) {
        double ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        long result = unblock(ratio_val);
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "quantum_expire") == 0) {
        long result = quantum_expire();
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "finish") == 0) {
        long result = finish();
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "flush") == 0) {
        long result = flush();
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "schedule") == 0) {
        int command_val = atoi(scenario_find_arg(argc, names, values, "command"));
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        double ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        long result = schedule(command_val, prio_val, ratio_val);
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
