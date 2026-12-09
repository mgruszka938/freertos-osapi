#include "CUnit/CUnit.h"
#include "CUnit/Basic.h"

// This is some exemplary function that we will test
int someExemplaryfunctionToTest(void) {
    return 0;
}

void TEST_CASE_1(void) {
    CU_ASSERT_EQUAL(0, someExemplaryfunctionToTest()); // here we expect that the function should return 0 (which should pass)
    CU_ASSERT_EQUAL(1, someExemplaryfunctionToTest()); // here we expect that the function should return 1 (which should fail)
}

void unit_testing_example(void) {
    CU_pSuite myTestSuite;
    // initialize CUnit
    CU_initialize_registry();
    // create new test suite
    myTestSuite = CU_add_suite("my test suite", NULL, NULL);
    // add test to test suite
    CU_add_test(myTestSuite, "simple test case", TEST_CASE_1);

    // set verbose mode
    CU_basic_set_mode(CU_BRM_VERBOSE);
    // run all tests
    CU_basic_run_tests();
    // print results
    CU_basic_show_failures(CU_get_failure_list());
    // deinitialize CUnit
    CU_cleanup_registry();
}
