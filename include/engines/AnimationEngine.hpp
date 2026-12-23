// Animate a touch-aware face with an externally supplied millisecond clock.
#pragma once

#include "engines/TouchAnimation.hpp"
#include "interfaces/FaceRenderer.hpp"

class AnimationEngine {
public:
    explicit AnimationEngine(std::uint16_t width = 240, std::uint16_t height = 240);
    bool resize(std::uint16_t width, std::uint16_t height);
    void render(std::uint32_t nowMs, Mood mood, const TouchFrame& touch, FaceRenderer& output);

private:
    struct Pose {
        float eyeWidth, eyeHeight, tilt, arc, mouthWidth, curve, opening, blush, hearts;
    };
    static Pose pose(Mood mood);
    Pose current() const;
    Pose from_ = pose(Mood::IDLE);
    Mood target_ = Mood::IDLE;
    std::uint32_t previousMs_ = 0;
    std::uint32_t transitionMs_ = 0;
    std::uint32_t blinkMs_ = 0;
    bool started_ = false;
    float centerX_ = 120, centerY_ = 120, scale_ = 1;
};
