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
    void updateTouch(std::uint32_t nowMs);

    Pet& pet_;
    TouchAnimation animation_;
    std::uint32_t lastUpdateMs_;
    std::uint32_t inactiveMs_ = 0;
    std::uint32_t touchStartMs_ = 0;
    std::uint32_t soundStartMs_ = 0;
    bool touching_ = false;
    bool longTouchHandled_ = false;
    bool facePresent_ = false;
    bool reactingToSound_ = false;
};
