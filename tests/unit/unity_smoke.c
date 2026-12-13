#include <string.h>
#include "unity.h"

_Static_assert(__STDC_VERSION__ >= 201710L, "This test requires C17");

void setUp(void) {}
void tearDown(void) {}

static void smoke(void)
{
    const int values[] = {2, 4};
    TEST_ASSERT_EQUAL_INT(6, values[0] + values[1]);
}

static void assertion_probe(void)
{
    TEST_ASSERT_EQUAL_INT(4, 5);
}

int main(int argc, char **argv)
{
    UNITY_BEGIN();
    if (argc == 2 && strcmp(argv[1], "--fail") == 0) {
        RUN_TEST(assertion_probe);
    } else {
        RUN_TEST(smoke);
    }
    return UNITY_END();
}
