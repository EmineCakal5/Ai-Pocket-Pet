// Apply bounded changes and resolve the current expression in priority order.
#include "core/Pet.hpp"

namespace {
constexpr int minLevel = 0;
constexpr int maxLevel = 100;
constexpr int sleepyEnergy = 20;
constexpr int sadHappiness = 30;
constexpr int highAffection = 80;
constexpr int happyHappiness = 75;

std::uint8_t adjustedLevel(int level, int delta) {
    // Check before addition so even extreme signed deltas cannot overflow.
    if (delta >= maxLevel - level) return maxLevel;
    if (delta <= minLevel - level) return minLevel;
    return static_cast<std::uint8_t>(level + delta);
}
}  // namespace

void Pet::adjustHappiness(int delta) {
    happiness_ = adjustedLevel(happiness_, delta);
}

void Pet::adjustEnergy(int delta) {
    energy_ = adjustedLevel(energy_, delta);
}

void Pet::adjustAffection(int delta) {
    affection_ = adjustedLevel(affection_, delta);
}

void Pet::recordInteraction() {
    if (interactionCount_ < UINT32_MAX) ++interactionCount_;
}

Mood Pet::mood() const {
    if (lowBattery_ || energy_ <= sleepyEnergy) return Mood::SLEEPY;
    if (surprised_) return Mood::SURPRISED;
    if (happiness_ <= sadHappiness) return Mood::SAD;
    if (affection_ >= highAffection) return Mood::AFFECTION;
    if (happiness_ >= happyHappiness) return Mood::HAPPY;
    return Mood::IDLE;
}
