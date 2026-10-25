#ifndef SCENARIO_PROGRAM_H
#define SCENARIO_PROGRAM_H

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

/* Fill dst with comma-separated floats. Returns the count stored. */
static inline int scenario_parse_floats(const char *text, float *dst, int cap)
{
    int n = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    while (*text != '\0' && n < cap) {
        char *end = NULL;
        float value;
        while (*text == ' ' || *text == ',') {
            text++;
        }
        if (*text == '\0') {
            break;
        }
        value = strtof(text, &end);
        if (end == text) {
            break;
        }
        dst[n++] = value;
        text = end;
    }
    return n;
}

/* Fill dst with comma-separated doubles. Returns the count stored. */
static inline int scenario_parse_doubles(const char *text, double *dst, int cap)
{
    int n = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    while (*text != '\0' && n < cap) {
        char *end = NULL;
        double value;
        while (*text == ' ' || *text == ',') {
            text++;
        }
        if (*text == '\0') {
            break;
        }
        value = strtod(text, &end);
        if (end == text) {
            break;
        }
        dst[n++] = value;
        text = end;
    }
    return n;
}

#define SCENARIO_MAX_HANDLES 32

static char scenario_handle_names[SCENARIO_MAX_HANDLES][64];
static void *scenario_handle_ptrs[SCENARIO_MAX_HANDLES];
static int scenario_handle_count;

static inline const char *scenario_handle_key(const char *name)
{
    if (name == NULL) {
        return "";
    }
    return name[0] == '@' ? name + 1 : name;
}

static inline void *scenario_handle_get(const char *name)
{
    int i;
    name = scenario_handle_key(name);
    for (i = 0; i < scenario_handle_count; i++) {
        if (strcmp(scenario_handle_names[i], name) == 0) {
            return scenario_handle_ptrs[i];
        }
    }
    return NULL;
}

static inline void scenario_handle_put(const char *name, void *ptr)
{
    int i;
    name = scenario_handle_key(name);
    if (name[0] == '\0') {
        return;
    }
    for (i = 0; i < scenario_handle_count; i++) {
        if (strcmp(scenario_handle_names[i], name) == 0) {
            scenario_handle_ptrs[i] = ptr;
            return;
        }
    }
    if (scenario_handle_count >= SCENARIO_MAX_HANDLES) {
        return;
    }
    snprintf(scenario_handle_names[scenario_handle_count], 64, "%s", name);
    scenario_handle_ptrs[scenario_handle_count] = ptr;
    scenario_handle_count++;
}

/* Write scenario text to a fresh file and return its path. The path stays
   valid for the rest of this process. */
static inline const char *scenario_temp_file(const char *contents)
{
    static char paths[8][64];
    static int count;
    char pattern[] = "/tmp/scenario-in-XXXXXX";
    int fd;
    size_t len;
    if (count >= 8) {
        return "";
    }
    fd = mkstemp(pattern);
    if (fd < 0) {
        return "";
    }
    len = contents == NULL ? 0 : strlen(contents);
    if (len > 0 && write(fd, contents, len) < 0) {
        close(fd);
        unlink(pattern);
        return "";
    }
    close(fd);
    snprintf(paths[count], sizeof paths[count], "%s", pattern);
    return paths[count++];
}

#endif
