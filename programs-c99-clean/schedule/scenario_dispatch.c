#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void finish_process(void);
extern void finish_all_processes(void);
extern void schedule(void);
extern void upgrade_process_prio(int prio, double ratio);
extern void unblock_process(double ratio);
extern void quantum_expire(void);
extern void block_process(void);
extern void add_process(int prio);
extern void init_prio_queue(int prio, int num_proc);
extern void initialize(void);
extern void dispatch(void);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "finish_process") == 0) {
        finish_process();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "finish_all_processes") == 0) {
        finish_all_processes();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "schedule") == 0) {
        schedule();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "upgrade_process_prio") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        double ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        upgrade_process_prio(prio_val, ratio_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "unblock_process") == 0) {
        double ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        unblock_process(ratio_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "quantum_expire") == 0) {
        quantum_expire();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "block_process") == 0) {
        block_process();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "add_process") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        add_process(prio_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "init_prio_queue") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        int num_proc_val = atoi(scenario_find_arg(argc, names, values, "num_proc"));
        init_prio_queue(prio_val, num_proc_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "initialize") == 0) {
        initialize();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "dispatch") == 0) {
        dispatch();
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
