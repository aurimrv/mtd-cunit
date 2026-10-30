#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include <stdio.h>
#include <stdlib.h>

#include "scenario_exec.h"

static const char *g_root = ".";

static void run_one(void)
{
    const char *id = CU_get_current_test()->pName;
    char golden[4096];
    char *got = NULL;
    char *exp = NULL;
    if (scenario_current_trace(g_root, id, &got) != 0) {
        CU_FAIL("scenario execution failed");
        return;
    }
    snprintf(golden, sizeof golden, "%s/golden/%s.trace", g_root, id);
    if (scenario_read_file_text(golden, &exp) != 0) {
        CU_FAIL("missing golden");
        free(got);
        return;
    }
    CU_ASSERT_STRING_EQUAL(got, exp);
    free(got);
    free(exp);
}

int main(int argc, char **argv)
{
    const char *root = ".";
    char **ids = NULL;
    int n_ids = 0;
    int i;
    int rc;
    unsigned failed;
    CU_pSuite suite;
    rc = scenario_parse_args(argc, argv, &root, &ids, &n_ids);
    if (rc != 0) {
        return rc;
    }
    g_root = root;
    if (CU_initialize_registry() != CUE_SUCCESS) {
        scenario_free_ids(ids, n_ids);
        return 1;
    }
    suite = CU_add_suite("dispatch", NULL, NULL);
    if (suite == NULL) {
        CU_cleanup_registry();
        scenario_free_ids(ids, n_ids);
        return 1;
    }
    for (i = 0; i < n_ids; i++) {
        if (CU_add_test(suite, ids[i], run_one) == NULL) {
            CU_cleanup_registry();
            scenario_free_ids(ids, n_ids);
            return 1;
        }
    }
    CU_basic_set_mode(CU_BRM_SILENT);
    CU_basic_run_tests();
    failed = CU_get_number_of_tests_failed();
    CU_cleanup_registry();
    scenario_free_ids(ids, n_ids);
    return failed == 0 ? 0 : 1;
}
