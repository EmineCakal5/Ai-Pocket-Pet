// Resolve timed reactions without reading a clock or blocking the caller.
#include "engines/PersonalityEngine.hpp"

namespace {
constexpr std::uint32_t surpriseMs = 1500;
constexpr std::uint32_t neglectIntervalMs = 60000;
constexpr int neglectPenalty = 5;
constexpr int shortTouchJoy = 15;
constexpr int longTouchJoy = 20;
constexpr int shortTouchBond = 5;
constexpr int longTouchBond = 15;
constexpr int faceJoy = 15;
}  // namespace

PersonalityEngine::PersonalityEngine(Pet& pet, std::uint32_t startMs)
    : pet_(pet), lastUpdateMs_(startMs) {}

void PersonalityEngine::rewardTouch(bool longTouch) {
    pet_.adjustHappiness(longTouch ? longTouchJoy : shortTouchJoy);
    pet_.adjustAffection(longTouch ? longTouchBond : shortTouchBond);
    pet_.recordInteraction();
}

void PersonalityEngine::updateTouch(std::uint32_t nowMs) {
    if (touching_ && !longTouchHandled_ && nowMs - touchStartMs_ >= TouchAnimation::longTouchMs) {
        rewardTouch(true);
        longTouchHandled_ = true;
    }
}

void PersonalityEngine::update(std::uint32_t nowMs) {
    const std::uint32_t elapsed = nowMs - lastUpdateMs_;
    lastUpdateMs_ = nowMs;
    animation_.advance(elapsed);
    updateTouch(nowMs);
    if (reactingToSound_ && nowMs - soundStartMs_ >= surpriseMs) {
        reactingToSound_ = false;
        pet_.setSurprised(false);
    }

    if (touching_ || facePresent_) return;

    // Charge only newly completed minutes, even after a large time step.
    const auto previousMinutes = inactiveMs_ / neglectIntervalMs;
    inactiveMs_ += elapsed > UINT32_MAX - inactiveMs_ ? UINT32_MAX - inactiveMs_ : elapsed;
    const auto minutes = inactiveMs_ / neglectIntervalMs - previousMinutes;
    pet_.adjustHappiness(-static_cast<int>(minutes) * neglectPenalty);
}

void PersonalityEngine::handle(Event event) {
    // Account for the previous state up to and including this timestamp.
    update(event.atMs);
    switch (event.type) {
        case EventType::TOUCH_START:
            if (!touching_) {
                touching_ = true;
                animation_.start();
                longTouchHandled_ = false;
                touchStartMs_ = event.atMs;
                inactiveMs_ = 0;
            }
            break;
        case EventType::TOUCH_END:
            animation_.release();
            if (touching_ && !longTouchHandled_) rewardTouch(false);
            touching_ = false;
            break;
        case EventType::LONG_TOUCH:
            // update() already checks the hold duration and ignores duplicates.
            break;
        case EventType::FACE_DETECTED:
            if (!facePresent_) {
                facePresent_ = true;
                inactiveMs_ = 0;
                pet_.adjustHappiness(faceJoy);
                pet_.recordInteraction();
            }
            break;
        case EventType::FACE_LOST:
            facePresent_ = false;
            break;
        case EventType::SOUND_DETECTED:
            soundStartMs_ = event.atMs;
            reactingToSound_ = true;
            pet_.setSurprised(true);
            break;
        case EventType::LOW_BATTERY:
        case EventType::BATTERY_RECOVERED:
            pet_.setLowBattery(event.type == EventType::LOW_BATTERY);
            break;
    }
}
