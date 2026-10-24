#ifndef SCENARIO_PROGRAM_H
#define SCENARIO_PROGRAM_H

#include <stddef.h>
#include <string.h>

/* Program-specific call. Return 0 when `call` is implemented, 1 otherwise.
   Write the return-channel text into ret (empty string for void). */
int scenario_dispatch(const char *call,
                      int argc,
                      const char *const *names,
                      const char *const *values,
                      char *ret,
                      size_t ret_sz);

static inline const char *scenario_find_arg(int argc,
                                           const char *const *names,
                                           const char *const *values,
                                           const char *name)
{
    int i;
    for (i = 0; i < argc; i++) {
        if (strcmp(names[i], name) == 0) {
            return values[i] != NULL ? values[i] : "";
        }
    }
    return "";
}

/* Fill dst with comma-separated integers. Returns the count stored. */
static inline int scenario_parse_ints(const char *text, int *dst, int cap)
{
    int n = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    while (*text != '\0' && n < cap) {
        int sign = 1;
        int value = 0;
        int saw = 0;
        while (*text == ' ' || *text == ',') {
            text++;
        }
        if (*text == '\0') {
            break;
        }
        if (*text == '-') {
            sign = -1;
            text++;
        }
        while (*text >= '0' && *text <= '9') {
            saw = 1;
            value = value * 10 + (*text - '0');
            text++;
        }
        if (!saw) {
            break;
        }
        dst[n++] = sign * value;
    }
    return n;
}

#endif
