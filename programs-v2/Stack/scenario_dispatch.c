#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void join(void *above, void *below);
extern int push(int value);
extern int pop(void);
extern int isEmpty(void);
extern int removeBottom(void);
extern void print_stack(void);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "join") == 0) {
        void * above_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "above"));
        if (above_ptr == NULL) return 1;
        void * below_ptr = scenario_handle_get(scenario_find_arg(argc, names, values, "below"));
        if (below_ptr == NULL) return 1;
        join(above_ptr, below_ptr);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "push") == 0) {
        int value_val = atoi(scenario_find_arg(argc, names, values, "value"));
        int result = push(value_val);
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "pop") == 0) {
        int result = pop();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "isEmpty") == 0) {
        int result = isEmpty();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "removeBottom") == 0) {
        int result = removeBottom();
        snprintf(ret, ret_sz, "%ld", (long)result);
        return 0;
    }
    if (strcmp(call, "print_stack") == 0) {
        print_stack();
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
