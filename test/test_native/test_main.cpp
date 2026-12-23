// Exercise the shared pet model and host time counter with Unity.
#include <climits>
#include <cstdint>
#include <unity.h>
#include "core/Pet.hpp"
#include "engines/PersonalityEngine.hpp"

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

void test_short_touch_is_counted_on_release_only() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_END, 0});
    engine.handle({EventType::TOUCH_START, 10});
    engine.handle({EventType::LONG_TOUCH, 809});
    TEST_ASSERT_EQUAL_UINT32(0, pet.interactionCount());
    engine.handle({EventType::TOUCH_END, 809});
    engine.handle({EventType::TOUCH_END, 810});
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
    TEST_ASSERT_EQUAL_UINT8(75, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(35, pet.affection());
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
}

void test_long_touch_threshold_and_duplicates() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    engine.handle({EventType::TOUCH_START, 700});
    engine.update(799);
    TEST_ASSERT_EQUAL_UINT32(0, pet.interactionCount());
    engine.update(800);
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
    engine.handle({EventType::LONG_TOUCH, 900});
    engine.handle({EventType::TOUCH_END, 1000});
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
    TEST_ASSERT_EQUAL_UINT8(80, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(45, pet.affection());
}

void test_long_touch_without_intermediate_updates() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    engine.handle({EventType::TOUCH_END, 800});
    TEST_ASSERT_EQUAL_UINT8(45, pet.affection());
    engine.handle({EventType::TOUCH_START, 900});
    engine.handle({EventType::TOUCH_END, 901});
    TEST_ASSERT_EQUAL_UINT8(50, pet.affection());
    TEST_ASSERT_EQUAL_UINT32(2, pet.interactionCount());
}

void test_face_presence_and_loss() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::FACE_DETECTED, 500});
    engine.handle({EventType::FACE_DETECTED, 90500});
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
    TEST_ASSERT_EQUAL_UINT32(0, engine.inactiveMs());
    TEST_ASSERT_EQUAL_UINT8(75, pet.happiness());
    engine.handle({EventType::FACE_LOST, 90500});
    engine.handle({EventType::FACE_LOST, 100000});
    engine.update(150500);
    TEST_ASSERT_EQUAL_UINT32(60000, engine.inactiveMs());
    TEST_ASSERT_EQUAL_UINT8(70, pet.happiness());
    TEST_ASSERT_TRUE(pet.mood() == Mood::IDLE);
    engine.handle({EventType::FACE_DETECTED, 150501});
    TEST_ASSERT_EQUAL_UINT32(2, pet.interactionCount());
}

void test_neglect_uses_complete_minutes_only() {
    Pet pet;
    PersonalityEngine engine(pet, 100);
    engine.update(60099);
    TEST_ASSERT_EQUAL_UINT8(60, pet.happiness());
    engine.update(60100);
    TEST_ASSERT_EQUAL_UINT8(55, pet.happiness());
    engine.update(360100);
    engine.update(360100);
    TEST_ASSERT_EQUAL_UINT8(30, pet.happiness());
    TEST_ASSERT_TRUE(pet.mood() == Mood::SAD);
    engine.handle({EventType::TOUCH_START, 360101});
    engine.update(460101);
    TEST_ASSERT_EQUAL_UINT32(0, engine.inactiveMs());
    engine.handle({EventType::TOUCH_END, 460101});
    engine.update(460102);
    TEST_ASSERT_EQUAL_UINT32(1, engine.inactiveMs());
}

void test_battery_masks_sound_and_touch_without_changing_energy() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::LOW_BATTERY, 0});
    engine.handle({EventType::SOUND_DETECTED, 0});
    engine.handle({EventType::TOUCH_START, 0});
    engine.handle({EventType::TOUCH_END, 100});
    TEST_ASSERT_TRUE(pet.mood() == Mood::SLEEPY);
    TEST_ASSERT_EQUAL_UINT8(80, pet.energy());
    engine.handle({EventType::BATTERY_RECOVERED, 1499});
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    engine.update(1500);
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
}

void test_sound_restarts_without_resetting_inactivity() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::SOUND_DETECTED, 0});
    engine.handle({EventType::SOUND_DETECTED, 1000});
    engine.update(2499);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    engine.update(2500);
    TEST_ASSERT_TRUE(pet.mood() == Mood::IDLE);
    TEST_ASSERT_EQUAL_UINT32(2500, engine.inactiveMs());
    TEST_ASSERT_EQUAL_UINT32(0, pet.interactionCount());
}

void test_timed_reactions_across_clock_wrap() {
    Pet pet;
    const std::uint32_t start = UINT32_MAX - 499;
    PersonalityEngine engine(pet, start);
    engine.handle({EventType::TOUCH_START, start});
    engine.handle({EventType::SOUND_DETECTED, start});
    engine.handle({EventType::TOUCH_END, 300});
    TEST_ASSERT_EQUAL_UINT8(45, pet.affection());
    engine.update(999);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    engine.update(1000);
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
    TEST_ASSERT_EQUAL_UINT32(700, engine.inactiveMs());
}

void test_touch_expression_and_three_second_return() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    TEST_ASSERT_EQUAL_FLOAT(0.75f, engine.touchFrame().eyeOpen);
    engine.update(350);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().eyeOpen);
    TEST_ASSERT_EQUAL_FLOAT(1, engine.touchFrame().smile);
    engine.update(799);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().hearts);
    engine.update(800);
    TEST_ASSERT_TRUE(engine.touchFrame().expression == Mood::AFFECTION);
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
    TEST_ASSERT_EQUAL_FLOAT(1, engine.touchFrame().hearts);
    engine.handle({EventType::TOUCH_END, 1200});
    const auto release = engine.touchFrame();
    TEST_ASSERT_EQUAL_FLOAT(0, release.eyeOpen);
    engine.update(1700);
    const auto opening = engine.touchFrame();
    TEST_ASSERT_EQUAL_FLOAT(0.5f, opening.eyeOpen);
    TEST_ASSERT_TRUE(opening.heartRise > release.heartRise);
    TEST_ASSERT_TRUE(opening.hearts > 0 && opening.hearts < 1);
    engine.handle({EventType::TOUCH_END, 2200});
    TEST_ASSERT_EQUAL_FLOAT(1, engine.touchFrame().eyeOpen);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().hearts);
    engine.update(4199);
    TEST_ASSERT_TRUE(engine.touchFrame().smile > 0);
    engine.update(4200);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().smile);
    TEST_ASSERT_TRUE(engine.touchFrame().expression == pet.mood());
    TEST_ASSERT_EQUAL_UINT8(80, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(45, pet.affection());
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
}

void test_short_release_and_retouch_across_wrap() {
    Pet pet;
    const auto start = UINT32_MAX - 199;
    PersonalityEngine engine(pet, start);
    engine.handle({EventType::TOUCH_START, start});
    engine.update(start + 100);
    const float before = engine.touchFrame().eyeOpen;
    engine.handle({EventType::TOUCH_END, start + 100});
    TEST_ASSERT_EQUAL_FLOAT(before, engine.touchFrame().eyeOpen);
    engine.update(200);
    TEST_ASSERT_TRUE(engine.touchFrame().eyeOpen > before);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().hearts);
    engine.handle({EventType::TOUCH_START, 201});
    engine.update(1001);
    TEST_ASSERT_TRUE(engine.touchFrame().expression == Mood::AFFECTION);
    TEST_ASSERT_EQUAL_UINT32(2, pet.interactionCount());
}

void test_higher_priority_moods_hide_touch_without_pausing_it() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    engine.handle({EventType::LOW_BATTERY, 800});
    TEST_ASSERT_TRUE(engine.touchFrame().expression == Mood::SLEEPY);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().hearts);
    engine.handle({EventType::BATTERY_RECOVERED, 900});
    TEST_ASSERT_EQUAL_FLOAT(1, engine.touchFrame().hearts);
    engine.handle({EventType::SOUND_DETECTED, 900});
    engine.handle({EventType::TOUCH_END, 900});
    TEST_ASSERT_TRUE(engine.touchFrame().expression == Mood::SURPRISED);
    engine.update(2400);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().hearts);
    TEST_ASSERT_TRUE(engine.touchFrame().smile > 0);
    engine.update(3900);
    TEST_ASSERT_EQUAL_FLOAT(0, engine.touchFrame().smile);
}

void test_touch_timer_with_large_update_after_partial_hold() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    engine.update(500);
    engine.update(499);  // UINT32_MAX milliseconds after the previous update.
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
    engine.handle({EventType::TOUCH_END, 499});
    TEST_ASSERT_EQUAL_UINT8(45, pet.affection());
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
}

void test_sound_timer_with_large_update_after_partial_reaction() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::FACE_DETECTED, 0});
    engine.handle({EventType::SOUND_DETECTED, 0});
    engine.update(500);
    engine.update(499);  // One full clock wrap minus one millisecond.
    TEST_ASSERT_TRUE(pet.mood() == Mood::HAPPY);
}

void test_energy_threshold_and_independent_battery_recovery() {
    Pet pet;
    PersonalityEngine engine(pet);
    pet.adjustEnergy(-59);
    engine.handle({EventType::SOUND_DETECTED, 0});
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    pet.adjustEnergy(-1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SLEEPY);
    engine.handle({EventType::LOW_BATTERY, 1});
    engine.handle({EventType::BATTERY_RECOVERED, 2});
    TEST_ASSERT_EQUAL_UINT8(20, pet.energy());
    TEST_ASSERT_TRUE(pet.mood() == Mood::SLEEPY);
    pet.adjustEnergy(1);
    TEST_ASSERT_TRUE(pet.mood() == Mood::SURPRISED);
    engine.handle({EventType::LOW_BATTERY, 3});
    pet.adjustEnergy(100);
    TEST_ASSERT_EQUAL_UINT8(100, pet.energy());
    TEST_ASSERT_TRUE(pet.mood() == Mood::SLEEPY);
    engine.handle({EventType::BATTERY_RECOVERED, 1500});
    TEST_ASSERT_TRUE(pet.mood() == Mood::IDLE);
}

void test_all_level_values_and_mood_priorities() {
    for (int level = 0; level <= 100; ++level) {
        Pet pet;
        pet.adjustHappiness(level - pet.happiness());
        TEST_ASSERT_EQUAL_UINT8(level, pet.happiness());
        const Mood base = level <= 30 ? Mood::SAD : level >= 75 ? Mood::HAPPY : Mood::IDLE;
        TEST_ASSERT_TRUE(pet.mood() == base);
        pet.adjustAffection(level - pet.affection());
        TEST_ASSERT_EQUAL_UINT8(level, pet.affection());
        TEST_ASSERT_TRUE(pet.mood() == (level >= 80 ? Mood::AFFECTION : base));
        pet.adjustEnergy(level - pet.energy());
        TEST_ASSERT_EQUAL_UINT8(level, pet.energy());
        pet.setSurprised(true);
        TEST_ASSERT_TRUE(pet.mood() == (level <= 20 ? Mood::SLEEPY : Mood::SURPRISED));
        pet.setLowBattery(true);
        TEST_ASSERT_TRUE(pet.mood() == Mood::SLEEPY);
    }
}

void test_long_touch_frame_progression_at_every_millisecond() {
    Pet pet;
    PersonalityEngine engine(pet);
    engine.handle({EventType::TOUCH_START, 0});
    auto previous = engine.touchFrame();
    for (unsigned t = 1; t <= 2000; ++t) {
        engine.update(t);
        const auto frame = engine.touchFrame();
        TEST_ASSERT_TRUE(frame.eyeOpen >= 0 && frame.eyeOpen <= previous.eyeOpen);
        TEST_ASSERT_TRUE(frame.smile >= previous.smile && frame.smile <= 1);
        TEST_ASSERT_TRUE(frame.heartRise >= previous.heartRise && frame.heartRise <= 1);
        TEST_ASSERT_EQUAL_FLOAT(t < 800 ? 0 : 1, frame.hearts);
        if (t == 349) TEST_ASSERT_TRUE(frame.eyeOpen > 0);
        if (t == 350) TEST_ASSERT_EQUAL_FLOAT(0, frame.eyeOpen);
        previous = frame;
    }
    TEST_ASSERT_EQUAL_FLOAT(1, previous.heartRise);
    engine.handle({EventType::TOUCH_END, 2000});
    for (unsigned t = 1; t <= 3000; ++t) {
        engine.update(2000 + t);
        const auto frame = engine.touchFrame();
        TEST_ASSERT_TRUE(frame.eyeOpen >= previous.eyeOpen && frame.eyeOpen <= 1);
        TEST_ASSERT_TRUE(frame.smile <= previous.smile && frame.smile >= 0);
        TEST_ASSERT_TRUE(frame.hearts <= previous.hearts && frame.hearts >= 0);
        TEST_ASSERT_TRUE((frame.hearts > 0) == (t < 650));
        TEST_ASSERT_TRUE((frame.expression == Mood::AFFECTION) == (t < 650));
        TEST_ASSERT_TRUE((frame.eyeOpen < 1) == (t < 1000));
        TEST_ASSERT_TRUE((frame.smile > 0) == (t < 3000));
        previous = frame;
    }
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
}

void test_face_and_touch_overlap_in_both_release_orders() {
    for (int faceFirst = 0; faceFirst <= 1; ++faceFirst) {
        Pet pet;
        PersonalityEngine engine(pet);
        engine.handle({EventType::FACE_DETECTED, 0});
        engine.handle({EventType::TOUCH_START, 100});
        engine.handle({faceFirst ? EventType::FACE_LOST : EventType::TOUCH_END, 900});
        engine.update(60900);
        TEST_ASSERT_EQUAL_UINT32(0, engine.inactiveMs());
        engine.handle({faceFirst ? EventType::TOUCH_END : EventType::FACE_LOST, 60900});
        engine.update(120899);
        TEST_ASSERT_EQUAL_UINT8(95, pet.happiness());
        engine.update(120900);
        TEST_ASSERT_EQUAL_UINT8(90, pet.happiness());
        TEST_ASSERT_EQUAL_UINT32(2, pet.interactionCount());
    }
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
    RUN_TEST(test_short_touch_is_counted_on_release_only);
    RUN_TEST(test_long_touch_threshold_and_duplicates);
    RUN_TEST(test_long_touch_without_intermediate_updates);
    RUN_TEST(test_face_presence_and_loss);
    RUN_TEST(test_neglect_uses_complete_minutes_only);
    RUN_TEST(test_battery_masks_sound_and_touch_without_changing_energy);
    RUN_TEST(test_sound_restarts_without_resetting_inactivity);
    RUN_TEST(test_timed_reactions_across_clock_wrap);
    RUN_TEST(test_touch_expression_and_three_second_return);
    RUN_TEST(test_short_release_and_retouch_across_wrap);
    RUN_TEST(test_higher_priority_moods_hide_touch_without_pausing_it);
    RUN_TEST(test_touch_timer_with_large_update_after_partial_hold);
    RUN_TEST(test_sound_timer_with_large_update_after_partial_reaction);
    RUN_TEST(test_energy_threshold_and_independent_battery_recovery);
    RUN_TEST(test_all_level_values_and_mood_priorities);
    RUN_TEST(test_long_touch_frame_progression_at_every_millisecond);
    RUN_TEST(test_face_and_touch_overlap_in_both_release_orders);
    return UNITY_END();
}
