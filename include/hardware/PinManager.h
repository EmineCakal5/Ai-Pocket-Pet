// Validate planned wiring at compile time without Arduino or a pin registry.
#pragma once
#include <cstddef>
#include "hardware/BoardConfig.h"

namespace PinManager {
using BoardConfig::Assignment;
using BoardConfig::Bus;
using BoardConfig::Direction;
using BoardConfig::Line;
using BoardConfig::Status;
enum class Result { Ok, Unassigned, Invalid, Reserved, Unverified, Unsupported, Conflict };

// All physical S3 GPIOs have digital input and output at the silicon level.
constexpr bool supports(int pin, Direction mode) {
    return BoardConfig::validGpio(pin) &&
        (mode == Direction::In || mode == Direction::Out || mode == Direction::InOut);
}

constexpr bool validLine(const Assignment& a) {
    return a.bus == Bus::Private ? a.line == Line::Private && a.busId == 0
         : a.bus == Bus::Spi ? (a.line == Line::Sclk || a.line == Line::Mosi)
                                 ? a.direction == Direction::Out
                                 : a.line == Line::Miso && a.direction == Direction::In
         : a.bus == Bus::I2c && (a.line == Line::Sda || a.line == Line::Scl)
                             && a.direction == Direction::InOut;
}

constexpr Result check(const Assignment& a) {
    return !validLine(a) ? Result::Unsupported
         : a.pin == BoardConfig::unassigned ? Result::Unassigned
         : !BoardConfig::validGpio(a.pin) ? Result::Invalid
         : !supports(a.pin, a.direction) ? Result::Unsupported
         : BoardConfig::status(a.pin) == Status::Available ? Result::Ok
         : BoardConfig::status(a.pin) == Status::Unverified ? Result::Unverified
         : Result::Reserved;
}

// Compare logical wiring separately from permission to use the physical pad.
constexpr bool conflict(const Assignment& a, const Assignment& b) {
    return a.pin != BoardConfig::unassigned && b.pin != BoardConfig::unassigned &&
        (a.bus != Bus::Private && a.bus == b.bus && a.busId == b.busId && a.line == b.line
            ? a.pin != b.pin || a.owner == b.owner || !validLine(a) || !validLine(b)
            : a.pin == b.pin);
}

template <std::size_t N>
constexpr bool conflictsEarlier(const Assignment (&pins)[N], std::size_t i, std::size_t count) {
    return count && (conflict(pins[i], pins[count - 1]) || conflictsEarlier(pins, i, count - 1));
}

template <std::size_t N>
constexpr Result validate(const Assignment (&pins)[N], std::size_t count = N) {
    return count == 0 ? Result::Ok
         : conflictsEarlier(pins, count - 1, count - 1) ? Result::Conflict
         : check(pins[count - 1]) == Result::Ok || check(pins[count - 1]) == Result::Unassigned
             ? validate(pins, count - 1) : check(pins[count - 1]);
}

template <std::size_t N>
constexpr std::size_t assigned(const Assignment (&pins)[N], std::size_t i = 0) {
    return i == N ? 0 : (pins[i].pin != BoardConfig::unassigned) + assigned(pins, i + 1);
}

static_assert(validate(BoardConfig::plan) == Result::Ok, "Invalid GPIO plan");
static_assert(assigned(BoardConfig::plan) == 0, "Verify PCB wiring before enabling assignments");
}
