#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

#include "Queue.h"

extern void init(QUEUE * pq);
extern int is_full(QUEUE * pq);
extern int is_empty(QUEUE * pq);
extern void enqueue(QUEUE * pq, char p[]);
extern char * dequeue(QUEUE * pq);
extern void display(QUEUE * pq);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "scenario_new_QUEUE") == 0) {
        QUEUE *result = calloc(1, sizeof(QUEUE));
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "init") == 0) {
        QUEUE * pq_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "pq"));
        if (pq_ptr == NULL) return 1;
        init(pq_ptr);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "is_full") == 0) {
        QUEUE * pq_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "pq"));
        if (pq_ptr == NULL) return 1;
        int result = is_full(pq_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "is_empty") == 0) {
        QUEUE * pq_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "pq"));
        if (pq_ptr == NULL) return 1;
        int result = is_empty(pq_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "enqueue") == 0) {
        QUEUE * pq_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "pq"));
        if (pq_ptr == NULL) return 1;
        char p_buf[8192];
        snprintf(p_buf, sizeof p_buf, "%s", scenario_find_arg(argc, names, values, "p"));
        enqueue(pq_ptr, p_buf);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "dequeue") == 0) {
        QUEUE * pq_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "pq"));
        if (pq_ptr == NULL) return 1;
        char * result = dequeue(pq_ptr);
        snprintf(ret, ret_sz, "%s", result != NULL ? result : "");
        return 0;
    }
    if (strcmp(call, "display") == 0) {
        QUEUE * pq_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "pq"));
        if (pq_ptr == NULL) return 1;
        display(pq_ptr);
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
