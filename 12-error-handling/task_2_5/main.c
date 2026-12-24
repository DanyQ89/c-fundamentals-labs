#include "header.h"

static int g_ignore_all = 0;
static int g_max_asserts = 0;
static int g_assert_cnt = 0;

void SystemOpen(int max_asserts) {
    g_max_asserts = max_asserts;
    g_assert_cnt = 0;
    g_ignore_all = 0;
    printf("SystemOpen: max_asserts = %d\n", max_asserts);
}

void SystemClose(void) {
    printf("SystemClose: Total asserts triggered: %d\n", g_assert_cnt);

}


int main() {
    printf("=== Error Handling System Test ===\n\n");

    // 1. Open system with limit of 3 asserts
    SystemOpen(3);

    // 2. Test 1: normal execution (condition true)
    printf("Test 1: condition true (assert will not trigger meow)\n");
    int x = 9;
    Assert(x == 10, "x should be equal to 10");
    printf("✓ Test 1 passed\n\n");

    // 3. Test 2: assert triggers (condition false)
    printf("Test 2: assert will trigger, showing dialog\n");
    printf("Choose:\n");
    printf("  - Ignore only this one → program continues\n");
    printf("  - Ignore all → subsequent asserts will not trigger\n");
    printf("  - Abort → program terminates\n\n");

    Assert(x == 20, "x should be equal to 20");
    printf("✓ Test 2 passed (you chose to continue)\n\n");

    // 4. Test 3: another assert
    printf("Test 3: another assert\n");
    Assert(x == 30, "x should be equal to 30");
    printf("✓ Test 3 passed\n\n");

    // 5. Test 4: FatalError
    printf("Test 4: FatalError (should show message and return from function)\n");
    FatalError(x == 100, "FatalError: x is not equal to 100", 1);
    printf("This line will not execute if FatalError triggered\n");


    for (;;) {
        int i = 0;
        Assert(i < 0);
    }

    // 6. Close system
    SystemClose();

    printf("\n=== Program completed successfully ===\n");
    return 0;
}