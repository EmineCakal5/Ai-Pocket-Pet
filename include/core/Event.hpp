// Describe hardware-independent inputs in chronological millisecond order.
#pragma once

#include <cstdint>

enum class EventType : std::uint8_t {
    TOUCH_START,
    TOUCH_END,
    LONG_TOUCH,
    FACE_DETECTED,
    FACE_LOST,
    SOUND_DETECTED,
    LOW_BATTERY,
    BATTERY_RECOVERED
};

struct Event {
    EventType type;
    std::uint32_t atMs;
};
