#include <check.h>
#include <stdio.h>
#include <stdlib.h>

#include "scenario_exec.h"

static const char *g_root = ".";
static char **g_ids = NULL;

START_TEST(test_scenario)
{
    const char *id = g_ids[_i];
    char golden[4096];
    char *got = NULL;
    char *exp = NULL;
    ck_assert_msg(scenario_current_trace(g_root, id, &got) == 0, "scenario execution failed");
    snprintf(golden, sizeof golden, "%s/golden/%s.trace", g_root, id);
    ck_assert_msg(scenario_read_file_text(golden, &exp) == 0, "missing golden");
    ck_assert_str_eq(got, exp);
    free(got);
    free(exp);
}
END_TEST

int main(int argc, char **argv)
{
    const char *root = ".";
    char **ids = NULL;
    int n_ids = 0;
    int failed;
    Suite *suite;
    TCase *tcase;
    SRunner *runner;
    int rc = scenario_parse_args(argc, argv, &root, &ids, &n_ids);
    if (rc != 0) {
        return rc;
    }
    g_root = root;
    g_ids = ids;
    suite = suite_create("dispatch");
    tcase = tcase_create("scenarios");
    if (n_ids > 0) {
        tcase_add_loop_test(tcase, test_scenario, 0, n_ids);
    }
    suite_add_tcase(suite, tcase);
    runner = srunner_create(suite);
    srunner_run_all(runner, CK_ENV);
    failed = srunner_ntests_failed(runner);
    srunner_free(runner);
    scenario_free_ids(ids, n_ids);
    return failed == 0 ? 0 : 1;
}
