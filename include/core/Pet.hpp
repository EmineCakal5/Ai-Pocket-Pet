// Own the pet's state and enforce level bounds independently of hardware.
#pragma once

#include "core/Mood.hpp"

class Pet {
public:
    const char* name() const { return "Emoş"; }
    std::uint8_t happiness() const { return happiness_; }
    std::uint8_t energy() const { return energy_; }
    std::uint8_t affection() const { return affection_; }
    std::uint32_t interactionCount() const { return interactionCount_; }
    Mood mood() const;

    void adjustHappiness(int delta);
    void adjustEnergy(int delta);
    void adjustAffection(int delta);
    void recordInteraction();
    void setSurprised(bool active) { surprised_ = active; }
    void setLowBattery(bool low) { lowBattery_ = low; }

private:
    std::uint32_t interactionCount_ = 0;
    std::uint8_t happiness_ = 60;
    std::uint8_t energy_ = 80;
    std::uint8_t affection_ = 30;
    bool surprised_ = false;
    bool lowBattery_ = false;
};
