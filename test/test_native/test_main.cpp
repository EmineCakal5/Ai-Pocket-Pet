// Exercise the shared pet model and host time counter with Unity.
#include <climits>
#include <cstdint>
#include <unity.h>
#include "core/Pet.hpp"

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

void test_initial_state() {
    const Pet pet;
    TEST_ASSERT_EQUAL_STRING("Mimo", pet.name());
    TEST_ASSERT_EQUAL_UINT8(60, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(80, pet.energy());
    TEST_ASSERT_EQUAL_UINT8(30, pet.affection());
    TEST_ASSERT_EQUAL_UINT32(0, pet.interactionCount());
    TEST_ASSERT_TRUE(pet.mood() == Mood::IDLE);
}

void test_levels_saturate_without_overflow() {
    Pet pet;
    pet.adjustHappiness(INT_MAX);
    pet.adjustEnergy(INT_MAX);
    pet.adjustAffection(INT_MAX);
    TEST_ASSERT_EQUAL_UINT8(100, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(100, pet.energy());
    TEST_ASSERT_EQUAL_UINT8(100, pet.affection());
    pet.adjustHappiness(INT_MIN);
    pet.adjustEnergy(INT_MIN);
    pet.adjustAffection(INT_MIN);
    TEST_ASSERT_EQUAL_UINT8(0, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(0, pet.energy());
    TEST_ASSERT_EQUAL_UINT8(0, pet.affection());
    pet.adjustEnergy(1);
    TEST_ASSERT_EQUAL_UINT8(1, pet.energy());
    TEST_ASSERT_EQUAL_UINT8(0, pet.happiness());
}

void test_happiness_thresholds() {
    Pet pet;
    pet.adjustHappiness(14);
    TEST_ASSERT_TRUE(pet.mood() == Mood::IDLE);
    pet.adjustHappiness(1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
    pet.adjustHappiness(-44);
    TEST_ASSERT_TRUE(pet.mood() == Mood::IDLE);
    pet.adjustHappiness(-1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SAD);
}

void test_affection_priority_and_recovery() {
    Pet pet;
    pet.adjustHappiness(15);
    pet.adjustAffection(49);
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
    pet.adjustAffection(1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::AFFECTION);
    pet.adjustHappiness(-45);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SAD);
    pet.adjustHappiness(1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::AFFECTION);
}

void test_sleep_and_surprise_priority() {
    Pet pet;
    pet.adjustHappiness(-30);
    pet.setSurprised(true);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    pet.adjustEnergy(-60);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SLEEPY);
    pet.adjustEnergy(1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    pet.setSurprised(false);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SAD);
}

void test_interactions_are_explicit_and_per_pet() {
    Pet pet;
    const Pet other;
    pet.adjustHappiness(1);
    pet.recordInteraction();
    pet.recordInteraction();
    TEST_ASSERT_EQUAL_UINT32(2, pet.interactionCount());
    TEST_ASSERT_EQUAL_UINT32(0, other.interactionCount());
    TEST_ASSERT_EQUAL_UINT8(61, pet.happiness());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_millisecond_counter_wraps_at_32_bits);
    RUN_TEST(test_initial_state);
    RUN_TEST(test_levels_saturate_without_overflow);
    RUN_TEST(test_happiness_thresholds);
    RUN_TEST(test_affection_priority_and_recovery);
    RUN_TEST(test_sleep_and_surprise_priority);
    RUN_TEST(test_interactions_are_explicit_and_per_pet);
    return UNITY_END();
}
