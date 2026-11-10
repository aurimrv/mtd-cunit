#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

#include "schedule.h"

extern Ele * new_ele(int new_num);
extern List * new_list(void);
extern List * append_ele(List * a_list, Ele * a_ele);
extern Ele * find_nth(List * f_list, int n);
extern List * del_ele(List * d_list, Ele * d_ele);
extern void free_ele(Ele * ptr);
extern void finish_process(void);
extern void finish_all_processes(void);
extern void schedule(void);
extern void upgrade_process_prio(int prio, float ratio);
extern void unblock_process(float ratio);
extern void quantum_expire(void);
extern void block_process(void);
extern Ele * new_process(int prio);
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
    if (strcmp(call, "scenario_new_Ele") == 0) {
        Ele *result = calloc(1, sizeof(Ele));
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "scenario_new_List") == 0) {
        List *result = calloc(1, sizeof(List));
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "new_ele") == 0) {
        int new_num_val = atoi(scenario_find_arg(argc, names, values, "new_num"));
        Ele * result = new_ele(new_num_val);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "new_list") == 0) {
        List * result = new_list();
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "append_ele") == 0) {
        List * a_list_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "a_list"));
        if (a_list_ptr == NULL) return 1;
        Ele * a_ele_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "a_ele"));
        if (a_ele_ptr == NULL) return 1;
        List * result = append_ele(a_list_ptr, a_ele_ptr);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "find_nth") == 0) {
        List * f_list_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "f_list"));
        if (f_list_ptr == NULL) return 1;
        int n_val = atoi(scenario_find_arg(argc, names, values, "n"));
        Ele * result = find_nth(f_list_ptr, n_val);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "del_ele") == 0) {
        List * d_list_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "d_list"));
        if (d_list_ptr == NULL) return 1;
        Ele * d_ele_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "d_ele"));
        if (d_ele_ptr == NULL) return 1;
        List * result = del_ele(d_list_ptr, d_ele_ptr);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "free_ele") == 0) {
        Ele * ptr_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "ptr"));
        if (ptr_ptr == NULL) return 1;
        free_ele(ptr_ptr);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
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
        float ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
        upgrade_process_prio(prio_val, ratio_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "unblock_process") == 0) {
        float ratio_val = atof(scenario_find_arg(argc, names, values, "ratio"));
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
    if (strcmp(call, "new_process") == 0) {
        int prio_val = atoi(scenario_find_arg(argc, names, values, "prio"));
        Ele * result = new_process(prio_val);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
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
