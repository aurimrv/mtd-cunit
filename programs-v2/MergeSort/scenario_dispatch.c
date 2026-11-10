#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

extern void arraycopy(int src[], int srcstart, int dest[], int deststart, int length);
extern void mergeSort(int list[], int len);
extern void merge(int list1[], int list1len, int list2[], int list2len, int temp[]);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "arraycopy") == 0) {
        int src_buf[4096];
        int src_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "src"), src_buf, 4096);
        int srcstart_val = atoi(scenario_find_arg(argc, names, values, "srcstart"));
        int dest_buf[4096];
        int dest_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "dest"), dest_buf, 4096);
        int deststart_val = atoi(scenario_find_arg(argc, names, values, "deststart"));
        int length_val = atoi(scenario_find_arg(argc, names, values, "length"));
        arraycopy(src_buf, srcstart_val, dest_buf, deststart_val, length_val);
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "mergeSort") == 0) {
        int list_buf[4096];
        int list_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "list"), list_buf, 4096);
        int len_val = atoi(scenario_find_arg(argc, names, values, "len"));
        mergeSort(list_buf, len_val);
        if (ret_sz > 0) {
            size_t used = 0;
            int i;
            ret[0] = '\0';
            for (i = 0; i < list_n && used + 1 < ret_sz; i++) {
                int wrote = snprintf(ret + used, ret_sz - used, "%s%d", i ? "," : "", list_buf[i]);
                if (wrote < 0) break;
                used += (size_t)wrote;
            }
        }
        return 0;
    }
    if (strcmp(call, "merge") == 0) {
        int list1_buf[4096];
        int list1_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "list1"), list1_buf, 4096);
        int list1len_val = atoi(scenario_find_arg(argc, names, values, "list1len"));
        int list2_buf[4096];
        int list2_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "list2"), list2_buf, 4096);
        int list2len_val = atoi(scenario_find_arg(argc, names, values, "list2len"));
        int temp_buf[4096];
        int temp_n = scenario_parse_ints(scenario_find_arg(argc, names, values, "temp"), temp_buf, 4096);
        merge(list1_buf, list1len_val, list2_buf, list2len_val, temp_buf);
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
