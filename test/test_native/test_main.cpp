// Exercise the shared pet model and host time counter with Unity.
#include <climits>
#include <initializer_list>
#include "hardware/PinManager.h"
#include "engines/AnimationEngine.hpp"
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
    TEST_ASSERT_EQUAL_STRING("Emoş", pet.name());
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

class CaptureRenderer : public FaceRenderer {
public:
    FaceFrame frame{};
    void draw(const FaceFrame& next) override { frame = next; }
};

FaceFrame sample(AnimationEngine& engine, std::uint32_t ms, Mood mood) {
    CaptureRenderer renderer;
    engine.render(ms, mood, {mood, 1, 0, 0, 0}, renderer);
    return renderer.frame;
}

void test_six_distinct_face_poses() {
    AnimationEngine idle, happy, sad, sleepy, surprised, affection;
    const auto calm = sample(idle, 0, Mood::IDLE);
    const auto joy = sample(happy, 0, Mood::HAPPY);
    const auto down = sample(sad, 0, Mood::SAD);
    const auto tired = sample(sleepy, 0, Mood::SLEEPY);
    const auto shock = sample(surprised, 0, Mood::SURPRISED);
    const auto love = sample(affection, 0, Mood::AFFECTION);
    TEST_ASSERT_TRUE(joy.mouthCurve > calm.mouthCurve && joy.eyeRadiusY < calm.eyeRadiusY);
    TEST_ASSERT_TRUE(down.mouthCurve < 0 && down.eyeTilt > 0);
    TEST_ASSERT_TRUE(tired.eyeRadiusY == 0 && tired.lidArc < 0);
    TEST_ASSERT_TRUE(shock.eyeRadiusY > calm.eyeRadiusY && shock.mouthOpening > joy.mouthOpening);
    TEST_ASSERT_TRUE(love.hearts == 1 && love.lidArc > 0 && love.blush > joy.blush);
}

void test_blink_closes_and_reopens_across_wrap() {
    AnimationEngine animation;
    const std::uint32_t start = UINT32_MAX - 3900;
    const auto initial = sample(animation, start, Mood::IDLE);
    const auto half = sample(animation, start + 3880, Mood::IDLE);
    const auto closed = sample(animation, start + 3920, Mood::IDLE);
    const auto open = sample(animation, start + 4000, Mood::IDLE);
    TEST_ASSERT_EQUAL_FLOAT(initial.eyeRadiusY / 2, half.eyeRadiusY);
    TEST_ASSERT_EQUAL_FLOAT(0, closed.eyeRadiusY);
    TEST_ASSERT_EQUAL_FLOAT(initial.eyeRadiusY, open.eyeRadiusY);
    TEST_ASSERT_EQUAL_FLOAT(initial.mouthCurve, closed.mouthCurve);
    TEST_ASSERT_EQUAL_FLOAT(0, sample(animation, start + 7920, Mood::IDLE).eyeRadiusY);
}

void test_retarget_preserves_intermediate_pose() {
    AnimationEngine animation;
    const auto idle = sample(animation, 0, Mood::IDLE);
    const auto start = sample(animation, 100, Mood::SAD);
    const auto mid = sample(animation, 260, Mood::SAD);
    const auto interrupted = sample(animation, 260, Mood::HAPPY);
    const auto finish = sample(animation, 580, Mood::HAPPY);
    TEST_ASSERT_EQUAL_FLOAT(idle.mouthCurve, start.mouthCurve);
    TEST_ASSERT_TRUE(mid.mouthCurve < idle.mouthCurve && mid.mouthCurve > -13);
    TEST_ASSERT_EQUAL_FLOAT(mid.mouthCurve, interrupted.mouthCurve);
    TEST_ASSERT_EQUAL_FLOAT(mid.eyeRadiusY, interrupted.eyeRadiusY);
    TEST_ASSERT_TRUE(finish.mouthCurve > idle.mouthCurve);
    TEST_ASSERT_EQUAL_FLOAT(finish.mouthCurve, sample(animation, 800, Mood::HAPPY).mouthCurve);
}

void test_display_scaling_and_round_bounds() {
    AnimationEngine animation;
    const auto base = sample(animation, 0, Mood::IDLE);
    TEST_ASSERT_TRUE(animation.resize(320, 120));
    const auto wide = sample(animation, 0, Mood::IDLE);
    TEST_ASSERT_EQUAL_FLOAT(160, wide.centerX);
    TEST_ASSERT_EQUAL_FLOAT(60, wide.centerY);
    TEST_ASSERT_EQUAL_FLOAT(base.eyeOffset / 2, wide.eyeOffset);
    TEST_ASSERT_EQUAL_FLOAT(base.mouthHalfWidth / 2, wide.mouthHalfWidth);
    TEST_ASSERT_FALSE(animation.resize(0, 240));
    TEST_ASSERT_EQUAL_FLOAT(wide.scale, sample(animation, 0, Mood::IDLE).scale);
    TEST_ASSERT_TRUE(animation.resize(480, 640));
    const auto tall = sample(animation, 0, Mood::IDLE);
    TEST_ASSERT_EQUAL_FLOAT(2, tall.scale);
    TEST_ASSERT_EQUAL_FLOAT(320, tall.centerY);
    for (Mood mood : {Mood::IDLE, Mood::HAPPY, Mood::SAD, Mood::SURPRISED,
                      Mood::SLEEPY, Mood::AFFECTION}) {
        AnimationEngine square;
        const auto f = sample(square, 0, mood);
        const float dx = f.eyeOffset + f.eyeRadiusX;
        const float dy = f.centerY - f.eyeY + f.eyeRadiusY;
        TEST_ASSERT_TRUE(dx*dx + dy*dy < f.centerX*f.centerX);
        TEST_ASSERT_TRUE(f.mouthY + f.mouthOpening + f.mouthCurve < 240);
        TEST_ASSERT_TRUE(f.heartY > 0);
    }
}

void test_real_touch_drives_face_without_changing_scores() {
    Pet pet;
    PersonalityEngine engine(pet);
    AnimationEngine animation;
    CaptureRenderer renderer;
    engine.handle({EventType::TOUCH_START, 0});
    animation.render(0, pet.mood(), engine.touchFrame(), renderer);
    TEST_ASSERT_EQUAL_FLOAT(15, renderer.frame.eyeRadiusY);
    engine.update(800);
    animation.render(800, pet.mood(), engine.touchFrame(), renderer);
    const auto held = renderer.frame;
    TEST_ASSERT_EQUAL_FLOAT(0, held.eyeRadiusY);
    TEST_ASSERT_EQUAL_FLOAT(1, held.hearts);
    engine.handle({EventType::TOUCH_END, 900});
    engine.update(1400);
    animation.render(1400, pet.mood(), engine.touchFrame(), renderer);
    TEST_ASSERT_TRUE(renderer.frame.heartY < held.heartY);
    TEST_ASSERT_TRUE(renderer.frame.eyeRadiusY > 0 && renderer.frame.hearts < 1);
    engine.update(4000);
    animation.render(4000, pet.mood(), engine.touchFrame(), renderer);
    TEST_ASSERT_EQUAL_FLOAT(0, renderer.frame.hearts);
    TEST_ASSERT_EQUAL_FLOAT(12, renderer.frame.eyeRadiusY);
    TEST_ASSERT_EQUAL_UINT32(1, pet.interactionCount());
    TEST_ASSERT_EQUAL_UINT8(80, pet.happiness());
    TEST_ASSERT_EQUAL_UINT8(45, pet.affection());
}

namespace {
using namespace BoardConfig;
using namespace PinManager;

void test_gpio_invalid() {
    for (int pin : {-2, 22, 23, 24, 25, 49, 255}) {
        TEST_ASSERT_TRUE(check({Owner::Touch, "OUT", Direction::In, pin}) == Result::Invalid);
    }
}

void test_gpio_reserved() {
    for (int pin : {0, 3, 45, 46, 2, 48, 39, 40, 41, 42, 43, 44}) {
        TEST_ASSERT_TRUE(check({Owner::Display, "CS", Direction::Out, pin}) == Result::Reserved);
    }
}

void test_gpio_usb() {
    for (int pin : {19, 20}) {
        TEST_ASSERT_TRUE(status(pin) == Status::Usb);
        TEST_ASSERT_TRUE(check({Owner::Touch, "OUT", Direction::In, pin}) == Result::Reserved);
    }
}

void test_gpio_memory() {
    for (int pin = 26; pin <= 37; ++pin) {
        TEST_ASSERT_TRUE(status(pin) == Status::Memory);
        TEST_ASSERT_TRUE(check({Owner::Display, "CS", Direction::Out, pin}) == Result::Reserved);
    }
}

void test_gpio_capability() {
    TEST_ASSERT_TRUE(supports(46, Direction::Out));
    TEST_ASSERT_TRUE(supports(1, Direction::In));
    TEST_ASSERT_FALSE(supports(22, Direction::InOut));
    TEST_ASSERT_TRUE(check({Owner::Display, "SCLK", Direction::In, 4, Bus::Spi, 1, Line::Sclk})
                     == Result::Unsupported);
}

// Synthetic numbers below exercise topology only, never physical wiring.
void test_gpio_duplicate() {
    const Assignment pins[] = {{Owner::Display, "CS", Direction::Out, 4},
                               {Owner::MicroSD, "CS", Direction::Out, 4}};
    TEST_ASSERT_TRUE(validate(pins) == Result::Conflict);
    TEST_ASSERT_TRUE(conflict(pins[0], pins[0]));
}

void test_gpio_shared_spi() {
    const Assignment clk{Owner::Display, "CLK", Direction::Out, 4, Bus::Spi, 1, Line::Sclk};
    TEST_ASSERT_FALSE(conflict(clk, {Owner::MicroSD, "CLK", Direction::Out, 4, Bus::Spi, 1, Line::Sclk}));
    TEST_ASSERT_TRUE(conflict(clk, {Owner::MicroSD, "CLK", Direction::Out, 4, Bus::Spi, 2, Line::Sclk}));
    TEST_ASSERT_TRUE(conflict(clk, {Owner::MicroSD, "CLK", Direction::Out, 5, Bus::Spi, 1, Line::Sclk}));
    TEST_ASSERT_TRUE(conflict(clk, {Owner::MicroSD, "MOSI", Direction::Out, 4, Bus::Spi, 1, Line::Mosi}));
}

void test_gpio_shared_i2c() {
    const Assignment sda{Owner::Display, "SDA", Direction::InOut, 5, Bus::I2c, 0, Line::Sda};
    TEST_ASSERT_FALSE(conflict(sda, {Owner::Audio, "SDA", Direction::InOut, 5, Bus::I2c, 0, Line::Sda}));
    TEST_ASSERT_TRUE(conflict(sda, {Owner::Audio, "SCL", Direction::InOut, 5, Bus::I2c, 0, Line::Scl}));
    TEST_ASSERT_TRUE(conflict(sda, {Owner::Camera, "SCCB", Direction::InOut, 5}));
}

void test_gpio_unverified() {
    const Assignment pin{Owner::Touch, "OUT", Direction::In, 4};
    TEST_ASSERT_TRUE(check(pin) == Result::Unverified);
    for (int i = 0; i <= 48; ++i) {
        TEST_ASSERT_FALSE(status(i) == Status::Available);
    }
}

void test_gpio_plan() {
    TEST_ASSERT_TRUE(validate(plan) == Result::Ok);
    TEST_ASSERT_EQUAL_UINT32(0, assigned(plan));
    for (const Assignment& a : plan) {
        TEST_ASSERT_TRUE(check(a) == Result::Unassigned);
    }
}
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_gpio_invalid);
    RUN_TEST(test_gpio_reserved);
    RUN_TEST(test_gpio_usb);
    RUN_TEST(test_gpio_memory);
    RUN_TEST(test_gpio_capability);
    RUN_TEST(test_gpio_duplicate);
    RUN_TEST(test_gpio_shared_spi);
    RUN_TEST(test_gpio_shared_i2c);
    RUN_TEST(test_gpio_unverified);
    RUN_TEST(test_gpio_plan);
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
    RUN_TEST(test_six_distinct_face_poses);
    RUN_TEST(test_blink_closes_and_reopens_across_wrap);
    RUN_TEST(test_retarget_preserves_intermediate_pose);
    RUN_TEST(test_display_scaling_and_round_bounds);
    RUN_TEST(test_real_touch_drives_face_without_changing_scores);
    return UNITY_END();
}
