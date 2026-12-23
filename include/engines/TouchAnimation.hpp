// Describe the temporary touch expression in normalized, display-independent units.
#pragma once

#include "core/Mood.hpp"

struct TouchFrame {
    Mood expression;
    float eyeOpen;  // 1 leaves the underlying expression unchanged.
    float smile;
    float hearts;
    float heartRise;
};

class TouchAnimation {
public:
    static constexpr std::uint32_t longTouchMs = 800;
    void start();
    void release();
    void advance(std::uint32_t elapsedMs);
    TouchFrame frame(Mood mood) const;

private:
    enum class Phase { Rest, Holding, Releasing };
    Phase phase_ = Phase::Rest;
    std::uint32_t heldMs_ = 0;
    std::uint32_t releasedMs_ = 0;
};
