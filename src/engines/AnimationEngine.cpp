// Blend facial poses, apply blinking and touch, then scale for the display.
#include "engines/AnimationEngine.hpp"

namespace {
constexpr std::uint32_t blendMs = 320;
constexpr std::uint32_t blinkPeriodMs = 4000;
constexpr std::uint32_t halfBlinkMs = 80;
constexpr float designSize = 240;

float ease(float t) { return t * t * (3 - 2 * t); }
float mix(float a, float b, float t) { return a + (b - a) * t; }
}  // namespace

AnimationEngine::AnimationEngine(std::uint16_t width, std::uint16_t height) {
    resize(width, height);
}

bool AnimationEngine::resize(std::uint16_t width, std::uint16_t height) {
    if (!width || !height) return false;
    centerX_ = width * 0.5f;
    centerY_ = height * 0.5f;
    scale_ = (width < height ? width : height) / designSize;
    return true;
}

AnimationEngine::Pose AnimationEngine::pose(Mood mood) {
    // Eye radii, tilt in radians, eyelid arc, mouth width/curve/opening, blush, hearts.
    switch (mood) {
        case Mood::HAPPY:     return {14, 12, 0, 13, 23, 21, 6, .85f, 0};
        case Mood::SAD:       return {11, 15, .35f, -6, 15, -13, 0, .2f, 0};
        case Mood::SLEEPY:    return {15, 0, 0, -8, 6, 0, 5, .15f, 0};
        case Mood::SURPRISED: return {17, 25, 0, 0, 10, 0, 13, .1f, 0};
        case Mood::AFFECTION: return {15, 0, 0, 16, 19, 18, 2, 1, 1};
        case Mood::IDLE:      break;
    }
    return {12, 20, 0, 6, 15, 9, 0, .35f, 0};
}

AnimationEngine::Pose AnimationEngine::current() const {
    const float t = ease(static_cast<float>(transitionMs_) / blendMs);
    const Pose p = pose(target_);
    return {mix(from_.eyeWidth, p.eyeWidth, t), mix(from_.eyeHeight, p.eyeHeight, t),
            mix(from_.tilt, p.tilt, t), mix(from_.arc, p.arc, t),
            mix(from_.mouthWidth, p.mouthWidth, t), mix(from_.curve, p.curve, t),
            mix(from_.opening, p.opening, t), mix(from_.blush, p.blush, t),
            mix(from_.hearts, p.hearts, t)};
}

void AnimationEngine::render(std::uint32_t nowMs, Mood mood, const TouchFrame& touch,
                             FaceRenderer& output) {
    const std::uint32_t elapsed = started_ ? nowMs - previousMs_ : 0;
    previousMs_ = nowMs;
    if (!started_) {
        from_ = pose(mood);
        target_ = mood;
        started_ = true;
    }
    transitionMs_ += elapsed < blendMs - transitionMs_ ? elapsed : blendMs - transitionMs_;
    if (mood != target_) {
        from_ = current();  // Retarget even halfway through a transition without a jump.
        target_ = mood;
        transitionMs_ = 0;
    }
    blinkMs_ = (blinkMs_ + elapsed % blinkPeriodMs) % blinkPeriodMs;
    const auto distance = blinkPeriodMs - blinkMs_;
    float blink = 1;
    if (distance < 2 * halfBlinkMs) {
        const auto offset = distance > halfBlinkMs ? distance - halfBlinkMs : halfBlinkMs - distance;
        blink = ease(static_cast<float>(offset) / halfBlinkMs);
    }

    const Pose p = current();
    const float s = scale_;
    const float smile = touch.smile;
    const float hearts = p.hearts + (1 - p.hearts) * touch.hearts;
    output.draw({centerX_, centerY_, s, 44*s, centerY_ - 6*s,
                 p.eyeWidth*s, p.eyeHeight*blink*touch.eyeOpen*s, p.tilt,
                 mix(p.arc, 15, smile)*s, centerY_ + 27*s,
                 mix(p.mouthWidth, 21, smile)*s, mix(p.curve, 22, smile)*s,
                 p.opening*(1 - smile)*s, mix(p.blush, 1, smile), hearts,
                 centerY_ - (55 + 24*touch.heartRise)*s});
}
