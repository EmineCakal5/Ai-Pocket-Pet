// Define the six expressions shared by the pet and future renderers.
#pragma once

#include <cstdint>

enum class Mood : std::uint8_t {
    IDLE,
    HAPPY,
    SAD,
    SLEEPY,
    SURPRISED,
    AFFECTION
};
