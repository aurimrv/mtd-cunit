#include <stdio.h>
#include <stdlib.h>

#include "scenario_exec.h"
#include "unity.h"

static const char *g_root = ".";
static const char *g_id = NULL;

void setUp(void)
{
}

void tearDown(void)
{
}

static void test_scenario(void)
{
    char golden[4096];
    char *got = NULL;
    char *exp = NULL;
    if (scenario_current_trace(g_root, g_id, &got) != 0) {
        TEST_FAIL_MESSAGE("scenario execution failed");
        return;
    }
    snprintf(golden, sizeof golden, "%s/golden/%s.trace", g_root, g_id);
    if (scenario_read_file_text(golden, &exp) != 0) {
        free(got);
        TEST_FAIL_MESSAGE("missing golden");
        return;
    }
    TEST_ASSERT_EQUAL_STRING(exp, got);
    free(got);
    free(exp);
}

int main(int argc, char **argv)
{
    const char *root = ".";
    char **ids = NULL;
    int n_ids = 0;
    int i;
    int failed;
    int rc = scenario_parse_args(argc, argv, &root, &ids, &n_ids);
    if (rc != 0) {
        return rc;
    }
    g_root = root;
    UNITY_BEGIN();
    for (i = 0; i < n_ids; i++) {
        g_id = ids[i];
        RUN_TEST(test_scenario);
    }
    failed = UNITY_END();
    scenario_free_ids(ids, n_ids);
    return failed == 0 ? 0 : 1;
}
