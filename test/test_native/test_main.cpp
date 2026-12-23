// Check the host test runner and the width of the future millisecond counter.
#include <cstdint>
#include <unity.h>

#ifdef ARDUINO
#error "Run this suite in the native environment"
#endif

void setUp() {}
void tearDown() {}

void test_millisecond_counter_wraps_at_32_bits() {
    std::uint32_t ticks = UINT32_MAX;
    ++ticks;
    TEST_ASSERT_EQUAL_UINT32(0, ticks);
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_millisecond_counter_wraps_at_32_bits);
    return UNITY_END();
}
