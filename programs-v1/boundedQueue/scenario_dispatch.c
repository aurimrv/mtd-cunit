#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

#include "boundedQueue.h"

extern BoundedQueue * createQueue(int maxElements);
extern void enqueue(BoundedQueue * q, int e);
extern int isFull(BoundedQueue * q);
extern int isEmpty(BoundedQueue * q);
extern int dequeue(BoundedQueue * q);
extern void printBoundedQueue(BoundedQueue * q);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "scenario_new_BoundedQueue") == 0) {
        BoundedQueue *result = calloc(1, sizeof(BoundedQueue));
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "createQueue") == 0) {
        int maxElements_val = atoi(scenario_find_arg(argc, names, values, "maxElements"));
        BoundedQueue * result = createQueue(maxElements_val);
        if (result != NULL) {
            scenario_handle_put(scenario_find_arg(argc, names, values, "__bind"), result);
            snprintf(ret, ret_sz, "%s", scenario_find_arg(argc, names, values, "__bind"));
        } else {
            snprintf(ret, ret_sz, "null");
        }
        return 0;
    }
    if (strcmp(call, "enqueue") == 0) {
        BoundedQueue * q_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "q"));
        if (q_ptr == NULL) return 1;
        int e_val = atoi(scenario_find_arg(argc, names, values, "e"));
        enqueue(q_ptr, e_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "isFull") == 0) {
        BoundedQueue * q_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "q"));
        if (q_ptr == NULL) return 1;
        int result = isFull(q_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "isEmpty") == 0) {
        BoundedQueue * q_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "q"));
        if (q_ptr == NULL) return 1;
        int result = isEmpty(q_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "dequeue") == 0) {
        BoundedQueue * q_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "q"));
        if (q_ptr == NULL) return 1;
        int result = dequeue(q_ptr);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "printBoundedQueue") == 0) {
        BoundedQueue * q_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "q"));
        if (q_ptr == NULL) return 1;
        printBoundedQueue(q_ptr);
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
