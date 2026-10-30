#include <stdio.h>
#include <stdlib.h>
#include <theft.h>

#include "scenario_exec.h"

static const char *g_root = ".";

static enum theft_alloc_res alloc_ignored(struct theft *t, void *env, void **output)
{
    (void)t;
    (void)env;
    *output = malloc(1);
    return *output == NULL ? THEFT_ALLOC_ERROR : THEFT_ALLOC_OK;
}

static void free_ignored(void *instance, void *env)
{
    (void)env;
    free(instance);
}

static enum theft_shrink_res shrink_none(struct theft *t, const void *instance, uint32_t tactic,
                                         void *env, void **output)
{
    (void)t;
    (void)instance;
    (void)tactic;
    (void)env;
    (void)output;
    return THEFT_SHRINK_NO_MORE_TACTICS;
}

static enum theft_trial_res trial_replay(struct theft *t, void *arg)
{
    const char *id = theft_hook_get_env(t);
    char golden[4096];
    char *got = NULL;
    char *exp = NULL;
    int same;
    (void)arg;
    if (scenario_current_trace(g_root, id, &got) != 0) {
        return THEFT_TRIAL_FAIL;
    }
    snprintf(golden, sizeof golden, "%s/golden/%s.trace", g_root, id);
    if (scenario_read_file_text(golden, &exp) != 0) {
        free(got);
        return THEFT_TRIAL_FAIL;
    }
    same = strcmp(got, exp) == 0;
    free(got);
    free(exp);
    return same ? THEFT_TRIAL_PASS : THEFT_TRIAL_FAIL;
}

static int replay_one(const char *id)
{
    struct theft_type_info info = {
        .alloc = alloc_ignored,
        .free = free_ignored,
        .shrink = shrink_none,
    };
    struct theft_run_config cfg = {
        .prop1 = trial_replay,
        .type_info = {&info},
        .name = id,
        .trials = 1,
        .hooks.env = (void *)id,
    };
    return theft_run(&cfg) == THEFT_RUN_PASS ? 0 : 1;
}

int main(int argc, char **argv)
{
    const char *root = ".";
    char **ids = NULL;
    int n_ids = 0;
    int i;
    int failed = 0;
    int rc = scenario_parse_args(argc, argv, &root, &ids, &n_ids);
    if (rc != 0) {
        return rc;
    }
    g_root = root;
    for (i = 0; i < n_ids; i++) {
        if (replay_one(ids[i]) != 0) {
            failed = 1;
        }
    }
    scenario_free_ids(ids, n_ids);
    return failed;
}
