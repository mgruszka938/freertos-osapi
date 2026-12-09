#include <CUnit/CUnit.h>
#include "osapi.h"


void TEST_Semaphore(void) {

    printf("Running test 22: semaphore                       ");
    
    osapi::Semaphore sem1(3, 3);

    // it should be possible to acquire the semaphore 3 times without timeout
    CU_ASSERT_TRUE(sem1.acquire(0));
    CU_ASSERT_TRUE(sem1.acquire(0));
    CU_ASSERT_TRUE(sem1.acquire(0));
    // this should not be possible
    CU_ASSERT_FALSE(sem1.acquire(0));

    // if we release the semaphore it should be possible to acquire it once more
    sem1.release();
    CU_ASSERT_TRUE(sem1.acquire(0));

    // this should not be possible
    CU_ASSERT_FALSE(sem1.acquire(0));

    // check blocking
    unsigned int time1 = osapi::getSystemTime();
    CU_ASSERT_FALSE(sem1.acquire(100));
    unsigned int time2 = osapi::getSystemTime();

    CU_ASSERT(time2 - time1 >= 100);
    CU_ASSERT(time2 - time1 < 102);
}
