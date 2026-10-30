#ifndef SCENARIO_EXEC_H
#define SCENARIO_EXEC_H

#include <stddef.h>

#define SCENARIO_MAX_STEPS 64
#define SCENARIO_MAX_ARGS 32
#define SCENARIO_MAX_OBS 32
#define SCENARIO_TEXT 8192
#define SCENARIO_LINE 16384

typedef struct scenario_arg {
    char name[128];
    char value[SCENARIO_TEXT];
} scenario_arg;

typedef struct scenario_step {
    char call[128];
    char bind[64];
    int argc;
    scenario_arg args[SCENARIO_MAX_ARGS];
} scenario_step;

typedef struct scenario_program {
    char observe[SCENARIO_MAX_OBS][64];
    int n_observe;
    scenario_step steps[SCENARIO_MAX_STEPS];
    int n_steps;
} scenario_program;

typedef struct scenario_event {
    int step;
    char channel[64];
    char value[SCENARIO_TEXT];
} scenario_event;

int scenario_load(const char *path, scenario_program *prog);
int scenario_execute(const scenario_program *prog, scenario_event *ev, int *n_ev, int cap);
int scenario_write_trace(const char *path, const scenario_event *ev, int n);
int scenario_read_trace(const char *path, scenario_event *ev, int cap, int *n);
int scenario_same(const scenario_event *a, int na, const scenario_event *b, int nb);
int scenario_format_trace(const scenario_event *ev, int n, char **text);
int scenario_read_file_text(const char *path, char **text);

/* Execute scenarios/<id>.steps and return the serialized trace. */
int scenario_current_trace(const char *root, const char *id, char **text);

/* Exactly one of --scenario or --testset. Caller frees ids with scenario_free_ids. */
int scenario_parse_args(int argc, char **argv, const char **root, char ***ids, int *n_ids);
void scenario_free_ids(char **ids, int n_ids);

#endif
