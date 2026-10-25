#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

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

static void scenario_die_results(int passed)
{
    if (passed) {
        printf("Results: 1 passed, 0 failed out of 1 total tests\n");
    } else {
        printf("Results: 0 passed, 1 failed out of 1 total tests\n");
    }
    fflush(stdout);
}

static int scenario_unescape(const char *src, char *dst, size_t dst_sz)
{
    size_t n = 0;
    while (*src != '\0') {
        char ch = *src++;
        if (ch == '\\') {
            char esc = *src++;
            if (esc == 'n') {
                ch = '\n';
            } else if (esc == 't') {
                ch = '\t';
            } else if (esc == '\\') {
                ch = '\\';
            } else if (esc == '\0') {
                return -1;
            } else {
                ch = esc;
            }
        }
        if (n + 1 >= dst_sz) {
            return -1;
        }
        dst[n++] = ch;
    }
    dst[n] = '\0';
    return 0;
}

static void scenario_escape(const char *src, char *dst, size_t dst_sz)
{
    size_t n = 0;
    for (; *src != '\0' && n + 2 < dst_sz; src++) {
        unsigned char ch = (unsigned char)*src;
        if (ch == '\\' || ch == '\n' || ch == '\t') {
            dst[n++] = '\\';
            dst[n++] = (ch == '\n') ? 'n' : (ch == '\t') ? 't' : '\\';
        } else if (ch < 32) {
            continue;
        } else {
            dst[n++] = (char)ch;
        }
    }
    dst[n] = '\0';
}

static int scenario_load(const char *path, scenario_program *prog)
{
    FILE *file = fopen(path, "r");
    char line[SCENARIO_LINE];
    scenario_step *cur = NULL;
    if (file == NULL) {
        return -1;
    }
    memset(prog, 0, sizeof *prog);
    while (fgets(line, sizeof line, file) != NULL) {
        char *nl = strchr(line, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        if (strncmp(line, "observe ", 8) == 0) {
            if (prog->n_observe >= SCENARIO_MAX_OBS) {
                fclose(file);
                return -1;
            }
            snprintf(prog->observe[prog->n_observe], sizeof prog->observe[0], "%s", line + 8);
            prog->n_observe++;
        } else if (strncmp(line, "call ", 5) == 0) {
            if (prog->n_steps >= SCENARIO_MAX_STEPS) {
                fclose(file);
                return -1;
            }
            cur = &prog->steps[prog->n_steps++];
            memset(cur, 0, sizeof *cur);
            snprintf(cur->call, sizeof cur->call, "%s", line + 5);
        } else if (strncmp(line, "bind ", 5) == 0) {
            if (cur == NULL) {
                fclose(file);
                return -1;
            }
            snprintf(cur->bind, sizeof cur->bind, "%s", line + 5);
        } else if (strncmp(line, "arg ", 4) == 0) {
            char name[128];
            char *value;
            if (cur == NULL || cur->argc >= SCENARIO_MAX_ARGS) {
                fclose(file);
                return -1;
            }
            value = strchr(line + 4, ' ');
            if (value == NULL) {
                fclose(file);
                return -1;
            }
            *value = '\0';
            snprintf(name, sizeof name, "%s", line + 4);
            value++;
            snprintf(cur->args[cur->argc].name, sizeof cur->args[cur->argc].name, "%s", name);
            if (scenario_unescape(value, cur->args[cur->argc].value,
                                  sizeof cur->args[cur->argc].value) != 0) {
                fclose(file);
                return -1;
            }
            cur->argc++;
        } else {
            fclose(file);
            return -1;
        }
    }
    fclose(file);
    return (prog->n_steps > 0 && prog->n_observe > 0) ? 0 : -1;
}

static int scenario_wants(const scenario_program *prog, const char *channel)
{
    int i;
    for (i = 0; i < prog->n_observe; i++) {
        if (strcmp(prog->observe[i], channel) == 0) {
            return 1;
        }
    }
    return 0;
}

static int scenario_push(scenario_event *ev, int *n, int cap, int step, const char *channel, const char *value)
{
    if (*n >= cap) {
        return -1;
    }
    ev[*n].step = step;
    snprintf(ev[*n].channel, sizeof ev[*n].channel, "%s", channel);
    snprintf(ev[*n].value, sizeof ev[*n].value, "%s", value != NULL ? value : "");
    (*n)++;
    return 0;
}

static int scenario_read_file(const char *path, char *dst, size_t dst_sz)
{
    FILE *file = fopen(path, "r");
    size_t n;
    if (file == NULL) {
        dst[0] = '\0';
        return -1;
    }
    n = fread(dst, 1, dst_sz - 1, file);
    dst[n] = '\0';
    fclose(file);
    return 0;
}

static int scenario_execute(const scenario_program *prog, scenario_event *ev, int *n_ev, int cap)
{
    int s;
    *n_ev = 0;
    for (s = 0; s < prog->n_steps; s++) {
        const scenario_step *step = &prog->steps[s];
        const char *names[SCENARIO_MAX_ARGS];
        const char *values[SCENARIO_MAX_ARGS];
        int argc;
        char ret[SCENARIO_TEXT];
        char out_path[] = "/tmp/scenario-out-XXXXXX";
        char err_path[] = "/tmp/scenario-err-XXXXXX";
        int out_fd;
        int err_fd;
        int saved_out;
        int saved_err;
        int i;
        char captured_out[SCENARIO_TEXT];
        char captured_err[SCENARIO_TEXT];
        argc = step->argc;
        for (i = 0; i < step->argc; i++) {
            names[i] = step->args[i].name;
            values[i] = step->args[i].value;
        }
        if (step->bind[0] != '\0') {
            if (argc >= SCENARIO_MAX_ARGS) {
                return -1;
            }
            names[argc] = "__bind";
            values[argc] = step->bind;
            argc++;
        }
        ret[0] = '\0';
        out_fd = mkstemp(out_path);
        err_fd = mkstemp(err_path);
        if (out_fd < 0 || err_fd < 0) {
            return -1;
        }
        saved_out = dup(STDOUT_FILENO);
        saved_err = dup(STDERR_FILENO);
        dup2(out_fd, STDOUT_FILENO);
        dup2(err_fd, STDERR_FILENO);
        i = scenario_dispatch(step->call, argc, names, values, ret, sizeof ret);
        fflush(stdout);
        fflush(stderr);
        dup2(saved_out, STDOUT_FILENO);
        dup2(saved_err, STDERR_FILENO);
        close(saved_out);
        close(saved_err);
        close(out_fd);
        close(err_fd);
        scenario_read_file(out_path, captured_out, sizeof captured_out);
        scenario_read_file(err_path, captured_err, sizeof captured_err);
        unlink(out_path);
        unlink(err_path);
        if (i != 0) {
            fprintf(stderr, "scenario: unknown call %s\n", step->call);
            return -1;
        }
        if (scenario_wants(prog, "return")
            && scenario_push(ev, n_ev, cap, s + 1, "return", ret) != 0) {
            return -1;
        }
        if (scenario_wants(prog, "stdout")
            && scenario_push(ev, n_ev, cap, s + 1, "stdout", captured_out) != 0) {
            return -1;
        }
        if (scenario_wants(prog, "stderr")
            && scenario_push(ev, n_ev, cap, s + 1, "stderr", captured_err) != 0) {
            return -1;
        }
    }
    return 0;
}

static int scenario_write_trace(const char *path, const scenario_event *ev, int n)
{
    FILE *file = fopen(path, "w");
    int i;
    char escaped[SCENARIO_TEXT * 2];
    if (file == NULL) {
        return -1;
    }
    for (i = 0; i < n; i++) {
        scenario_escape(ev[i].value, escaped, sizeof escaped);
        fprintf(file, "%d\t%s\t%s\n", ev[i].step, ev[i].channel, escaped);
    }
    fclose(file);
    return 0;
}

static int scenario_read_trace(const char *path, scenario_event *ev, int cap, int *n)
{
    FILE *file = fopen(path, "r");
    char line[SCENARIO_LINE];
    *n = 0;
    if (file == NULL) {
        return -1;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        char *step_s;
        char *channel;
        char *value;
        char *nl = strchr(line, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        if (line[0] == '\0') {
            continue;
        }
        step_s = line;
        channel = strchr(step_s, '\t');
        if (channel == NULL) {
            fclose(file);
            return -1;
        }
        *channel++ = '\0';
        value = strchr(channel, '\t');
        if (value == NULL) {
            fclose(file);
            return -1;
        }
        *value++ = '\0';
        if (*n >= cap) {
            fclose(file);
            return -1;
        }
        ev[*n].step = atoi(step_s);
        snprintf(ev[*n].channel, sizeof ev[*n].channel, "%s", channel);
        if (scenario_unescape(value, ev[*n].value, sizeof ev[*n].value) != 0) {
            fclose(file);
            return -1;
        }
        (*n)++;
    }
    fclose(file);
    return 0;
}

static int scenario_same(const scenario_event *a, int na, const scenario_event *b, int nb)
{
    int i;
    if (na != nb) {
        return 0;
    }
    for (i = 0; i < na; i++) {
        if (a[i].step != b[i].step || strcmp(a[i].channel, b[i].channel) != 0
            || strcmp(a[i].value, b[i].value) != 0) {
            return 0;
        }
    }
    return 1;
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
