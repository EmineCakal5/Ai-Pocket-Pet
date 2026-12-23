// Translate events and elapsed time into changes to one existing pet.
#pragma once

#include "core/Event.hpp"
#include "core/Pet.hpp"
#include "engines/TouchAnimation.hpp"

class PersonalityEngine {
public:
    explicit PersonalityEngine(Pet& pet, std::uint32_t startMs = 0);
    void handle(Event event);
    void update(std::uint32_t nowMs);
    TouchFrame touchFrame() const { return animation_.frame(pet_.mood()); }
    std::uint32_t inactiveMs() const { return inactiveMs_; }

private:
    void rewardTouch(bool longTouch);

    Pet& pet_;
    TouchAnimation animation_;
    std::uint32_t lastUpdateMs_;
    std::uint32_t inactiveMs_ = 0;
    std::uint32_t untilLongTouchMs_ = 0;
    std::uint32_t surpriseRemainingMs_ = 0;
    bool touching_ = false;
    bool facePresent_ = false;
};
