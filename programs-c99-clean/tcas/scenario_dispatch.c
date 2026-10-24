#include "scenario_program.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void initialize(void);
extern int ALIM(void);
extern int Inhibit_Biased_Climb(void);
extern int alt_sep_test(void);

int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz)
{
    if (strcmp(call, "initialize") == 0) {
        initialize();
        if (ret_sz > 0) ret[0] = '\0';
        return 0;
    }
    if (strcmp(call, "ALIM") == 0) {
        long result = ALIM();
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "Inhibit_Biased_Climb") == 0) {
        long result = Inhibit_Biased_Climb();
        snprintf(ret, ret_sz, "%ld", result);
        return 0;
    }
    if (strcmp(call, "alt_sep_test") == 0) {
        long result = alt_sep_test();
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
