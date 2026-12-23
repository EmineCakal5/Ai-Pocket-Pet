// Ease the eyes and smile and float hearts independently of personality scores.
#include "engines/TouchAnimation.hpp"

namespace {
constexpr std::uint32_t closeMs = 350;
constexpr std::uint32_t reopenMs = 1000;
constexpr std::uint32_t fadeHeartsMs = 650;
constexpr std::uint32_t restMs = 3000;
constexpr std::uint32_t riseMs = 1200;
constexpr float squint = 0.75f;

float ease(std::uint32_t elapsed, std::uint32_t duration) {
    if (elapsed >= duration) return 1.0f;
    const float t = static_cast<float>(elapsed) / duration;
    return t * t * (3.0f - 2.0f * t);
}
}  // namespace

void TouchAnimation::start() {
    phase_ = Phase::Holding;
    heldMs_ = releasedMs_ = 0;
}

void TouchAnimation::release() {
    if (phase_ == Phase::Holding) phase_ = Phase::Releasing;
}

void TouchAnimation::advance(std::uint32_t elapsedMs) {
    if (phase_ == Phase::Holding) {
        constexpr auto fullRiseMs = longTouchMs + riseMs;
        heldMs_ = elapsedMs >= fullRiseMs - heldMs_ ? fullRiseMs : heldMs_ + elapsedMs;
    } else if (phase_ == Phase::Releasing) {
        if (elapsedMs >= restMs - releasedMs_) phase_ = Phase::Rest;
        else releasedMs_ += elapsedMs;
    }
}

TouchFrame TouchAnimation::frame(Mood mood) const {
    if (phase_ == Phase::Rest || mood == Mood::SLEEPY || mood == Mood::SURPRISED) {
        return {mood, 1, 0, 0, 0};
    }
    const bool affectionate = heldMs_ >= longTouchMs;
    const float closed = ease(heldMs_, closeMs);
    const float initialOpen = squint * (1 - closed);
    const float open = initialOpen + (1 - initialOpen) * ease(releasedMs_, reopenMs);
    const float smile = closed * (1 - ease(releasedMs_, restMs));
    const float hearts = affectionate ? 1 - ease(releasedMs_, fadeHeartsMs) : 0;
    const float rise = affectionate ? ease(heldMs_ - longTouchMs + releasedMs_, riseMs) : 0;
    return {hearts > 0 ? Mood::AFFECTION : mood, open, smile, hearts, rise};
}
