#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "scenario_exec.h"

/* The Proteum compile line lists this file only. The shared execution
   code is compiled into this translation unit so existing compile scripts
   keep working. Framework runners compile scenario_exec.c themselves and
   do not link this main. */
#include "scenario_exec.c"

static void scenario_die_results(int passed)
{
    if (passed) {
        printf("Results: 1 passed, 0 failed out of 1 total tests\n");
    } else {
        printf("Results: 0 passed, 1 failed out of 1 total tests\n");
    }
    fflush(stdout);
}

static void scenario_usage(const char *argv0)
{
    fprintf(stderr, "Usage: %s --scenario <id> [--capture] [--root <dir>]\n", argv0);
}

int main(int argc, char **argv)
{
    const char *id = NULL;
    const char *root = ".";
    int capture = 0;
    int i;
    char steps_path[512];
    char golden_path[512];
    scenario_program *prog = calloc(1, sizeof *prog);
    int cap = SCENARIO_MAX_STEPS * SCENARIO_MAX_OBS;
    scenario_event *got = calloc((size_t)cap, sizeof *got);
    scenario_event *exp = calloc((size_t)cap, sizeof *exp);
    int n_got = 0;
    int n_exp = 0;
    if (prog == NULL || got == NULL || exp == NULL) {
        fprintf(stderr, "scenario: out of memory\n");
        free(prog);
        free(got);
        free(exp);
        return 1;
    }

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--scenario") == 0 && i + 1 < argc) {
            id = argv[++i];
        } else if (strcmp(argv[i], "--root") == 0 && i + 1 < argc) {
            root = argv[++i];
        } else if (strcmp(argv[i], "--capture") == 0) {
            capture = 1;
        } else {
            scenario_usage(argv[0]);
            return 2;
        }
    }
    if (id == NULL || id[0] == '\0') {
        scenario_usage(argv[0]);
        return 2;
    }
    snprintf(steps_path, sizeof steps_path, "%s/scenarios/%s.steps", root, id);
    snprintf(golden_path, sizeof golden_path, "%s/golden/%s.trace", root, id);
    if (scenario_load(steps_path, prog) != 0) {
        fprintf(stderr, "scenario: cannot load %s\n", steps_path);
        scenario_die_results(0);
        free(prog);
        free(got);
        free(exp);
        return 1;
    }
    if (scenario_execute(prog, got, &n_got, cap) != 0) {
        scenario_die_results(0);
        free(prog);
        free(got);
        free(exp);
        return 1;
    }
    if (capture) {
        if (scenario_write_trace(golden_path, got, n_got) != 0) {
            fprintf(stderr, "scenario: cannot write %s\n", golden_path);
            scenario_die_results(0);
            free(prog);
            free(got);
            free(exp);
            return 1;
        }
        scenario_die_results(1);
        free(prog);
        free(got);
        free(exp);
        return 0;
    }
    if (scenario_read_trace(golden_path, exp, cap, &n_exp) != 0) {
        fprintf(stderr, "scenario: missing golden %s\n", golden_path);
        scenario_die_results(0);
        free(prog);
        free(got);
        free(exp);
        return 1;
    }
    if (!scenario_same(got, n_got, exp, n_exp)) {
        scenario_die_results(0);
        free(prog);
        free(got);
        free(exp);
        return 1;
    }
    scenario_die_results(1);
    free(prog);
    free(got);
    free(exp);
    return 0;
}
