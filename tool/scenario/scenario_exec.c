#define _GNU_SOURCE
#include "scenario_exec.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "scenario_program.h"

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

int scenario_load(const char *path, scenario_program *prog)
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

static int scenario_read_capped(const char *path, char *dst, size_t dst_sz)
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

int scenario_execute(const scenario_program *prog, scenario_event *ev, int *n_ev, int cap)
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
        scenario_read_capped(out_path, captured_out, sizeof captured_out);
        scenario_read_capped(err_path, captured_err, sizeof captured_err);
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

static int scenario_write_events(FILE *file, const scenario_event *ev, int n)
{
    int i;
    char escaped[SCENARIO_TEXT * 2];
    for (i = 0; i < n; i++) {
        scenario_escape(ev[i].value, escaped, sizeof escaped);
        if (fprintf(file, "%d\t%s\t%s\n", ev[i].step, ev[i].channel, escaped) < 0) {
            return -1;
        }
    }
    return 0;
}

int scenario_write_trace(const char *path, const scenario_event *ev, int n)
{
    FILE *file = fopen(path, "w");
    int rc;
    if (file == NULL) {
        return -1;
    }
    rc = scenario_write_events(file, ev, n);
    fclose(file);
    return rc;
}

int scenario_format_trace(const scenario_event *ev, int n, char **text)
{
    char *buf = NULL;
    size_t sz = 0;
    FILE *file = open_memstream(&buf, &sz);
    if (file == NULL) {
        return -1;
    }
    if (scenario_write_events(file, ev, n) != 0) {
        fclose(file);
        free(buf);
        return -1;
    }
    if (fclose(file) != 0) {
        free(buf);
        return -1;
    }
    *text = buf;
    return 0;
}

int scenario_read_trace(const char *path, scenario_event *ev, int cap, int *n)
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

int scenario_same(const scenario_event *a, int na, const scenario_event *b, int nb)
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

int scenario_read_file_text(const char *path, char **text)
{
    FILE *file = fopen(path, "rb");
    long sz;
    char *buf;
    if (file == NULL) {
        return -1;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return -1;
    }
    sz = ftell(file);
    if (sz < 0) {
        fclose(file);
        return -1;
    }
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return -1;
    }
    buf = malloc((size_t)sz + 1);
    if (buf == NULL) {
        fclose(file);
        return -1;
    }
    if (sz > 0 && fread(buf, 1, (size_t)sz, file) != (size_t)sz) {
        free(buf);
        fclose(file);
        return -1;
    }
    buf[sz] = '\0';
    fclose(file);
    *text = buf;
    return 0;
}

int scenario_current_trace(const char *root, const char *id, char **text)
{
    char steps[4096];
    scenario_program *prog;
    scenario_event *got;
    int cap = SCENARIO_MAX_STEPS * SCENARIO_MAX_OBS;
    int n = 0;
    int rc;
    snprintf(steps, sizeof steps, "%s/scenarios/%s.steps", root, id);
    prog = calloc(1, sizeof *prog);
    got = calloc((size_t)cap, sizeof *got);
    if (prog == NULL || got == NULL) {
        fprintf(stderr, "scenario: out of memory\n");
        free(prog);
        free(got);
        return -1;
    }
    if (scenario_load(steps, prog) != 0) {
        fprintf(stderr, "scenario: cannot load %s\n", steps);
        free(prog);
        free(got);
        return -1;
    }
    if (scenario_execute(prog, got, &n, cap) != 0) {
        free(prog);
        free(got);
        return -1;
    }
    rc = scenario_format_trace(got, n, text);
    free(prog);
    free(got);
    return rc;
}

static void scenario_selection_usage(const char *argv0)
{
    fprintf(stderr, "Usage: %s (--scenario <id> | --testset <path>) [--root <dir>]\n", argv0);
}

static int scenario_push_id(char ***ids, int *n, int *cap, const char *id)
{
    char *copy;
    if (*n >= *cap) {
        int next = *cap == 0 ? 8 : *cap * 2;
        char **grown = realloc(*ids, (size_t)next * sizeof *grown);
        if (grown == NULL) {
            return -1;
        }
        *ids = grown;
        *cap = next;
    }
    copy = strdup(id);
    if (copy == NULL) {
        return -1;
    }
    (*ids)[*n] = copy;
    (*n)++;
    return 0;
}

static int scenario_read_testset(const char *path, char ***ids, int *n_ids)
{
    FILE *file = fopen(path, "r");
    char line[SCENARIO_LINE];
    int cap = 0;
    *ids = NULL;
    *n_ids = 0;
    if (file == NULL) {
        fprintf(stderr, "scenario: cannot read %s\n", path);
        return -1;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        char *nl = strchr(line, '\n');
        if (nl != NULL) {
            *nl = '\0';
        }
        if (line[0] == '\0') {
            continue;
        }
        if (scenario_push_id(ids, n_ids, &cap, line) != 0) {
            fclose(file);
            return -1;
        }
    }
    fclose(file);
    return 0;
}

int scenario_parse_args(int argc, char **argv, const char **root, char ***ids, int *n_ids)
{
    const char *scenario = NULL;
    const char *testset = NULL;
    int i;
    *root = ".";
    *ids = NULL;
    *n_ids = 0;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--scenario") == 0 && i + 1 < argc) {
            scenario = argv[++i];
        } else if (strcmp(argv[i], "--testset") == 0 && i + 1 < argc) {
            testset = argv[++i];
        } else if (strcmp(argv[i], "--root") == 0 && i + 1 < argc) {
            *root = argv[++i];
        } else {
            scenario_selection_usage(argv[0]);
            return 2;
        }
    }
    if ((scenario == NULL) == (testset == NULL) || (scenario != NULL && scenario[0] == '\0')) {
        scenario_selection_usage(argv[0]);
        return 2;
    }
    if (scenario != NULL) {
        int cap = 0;
        if (scenario_push_id(ids, n_ids, &cap, scenario) != 0) {
            return 1;
        }
        return 0;
    }
    if (scenario_read_testset(testset, ids, n_ids) != 0) {
        scenario_free_ids(*ids, *n_ids);
        *ids = NULL;
        *n_ids = 0;
        return 1;
    }
    return 0;
}

void scenario_free_ids(char **ids, int n_ids)
{
    int i;
    if (ids == NULL) {
        return;
    }
    for (i = 0; i < n_ids; i++) {
        free(ids[i]);
    }
    free(ids);
}
