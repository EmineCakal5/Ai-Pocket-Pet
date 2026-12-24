// Describe the board policy and planned signals without driving any pads.
#pragma once

namespace BoardConfig {
constexpr char variant[] = "ESP32-S3 N16R8";
constexpr int unassigned = -1;
enum class Status { Invalid, Memory, Usb, Strap, Uart, LedCandidate, Debug, Unverified, Available };

constexpr bool validGpio(int pin) {
    return (pin >= 0 && pin <= 21) || (pin >= 26 && pin <= 48);
}

constexpr Status status(int pin) {
    return !validGpio(pin) ? Status::Invalid
         : pin >= 26 && pin <= 37 ? Status::Memory
         : pin == 19 || pin == 20 ? Status::Usb
         : pin == 0 || pin == 3 || pin == 45 || pin == 46 ? Status::Strap
         : pin == 43 || pin == 44 ? Status::Uart
         : pin == 2 || pin == 48 ? Status::LedCandidate
         : pin >= 39 && pin <= 42 ? Status::Debug
         : Status::Unverified;
}

enum class Owner { Display, Touch, Camera, Audio, MicroSD };
enum class Direction { In, Out, InOut };
enum class Bus { Private, Spi, I2c };
enum class Line { Private, Sclk, Mosi, Miso, Sda, Scl };

struct Assignment {
    Owner owner;
    const char* signal;
    Direction direction;
    int pin;
    Bus bus;
    unsigned busId;
    Line line;

    constexpr Assignment(Owner device, const char* name, Direction mode, int gpio = unassigned,
                         Bus kind = Bus::Private, unsigned id = 0, Line wire = Line::Private)
        : owner(device), signal(name), direction(mode), pin(gpio), bus(kind), busId(id), line(wire) {}
};

// A planned signal is not permission to use a pad. SD transport remains unknown.
constexpr Assignment plan[] = {
    {Owner::Display, "SCLK", Direction::Out, unassigned, Bus::Spi, 1, Line::Sclk},
    {Owner::Display, "MOSI", Direction::Out, unassigned, Bus::Spi, 1, Line::Mosi},
    {Owner::Display, "CS", Direction::Out},
    {Owner::Display, "DC", Direction::Out},
    {Owner::Display, "RESET", Direction::Out},
    {Owner::Display, "BL", Direction::Out},
    {Owner::Touch, "OUT", Direction::In},
    {Owner::Camera, "D0", Direction::In},
    {Owner::Camera, "D1", Direction::In},
    {Owner::Camera, "D2", Direction::In},
    {Owner::Camera, "D3", Direction::In},
    {Owner::Camera, "D4", Direction::In},
    {Owner::Camera, "D5", Direction::In},
    {Owner::Camera, "D6", Direction::In},
    {Owner::Camera, "D7", Direction::In},
    {Owner::Camera, "XCLK", Direction::Out},
    {Owner::Camera, "PCLK", Direction::In},
    {Owner::Camera, "VSYNC", Direction::In},
    {Owner::Camera, "HREF", Direction::In},
    {Owner::Camera, "SCCB_SDA", Direction::InOut},
    {Owner::Camera, "SCCB_SCL", Direction::Out},
    {Owner::Camera, "PWDN", Direction::Out},
    {Owner::Camera, "RESET", Direction::Out},
    {Owner::Audio, "BCLK", Direction::Out},
    {Owner::Audio, "WS", Direction::Out},
    {Owner::Audio, "DATA_IN", Direction::In},
    {Owner::Audio, "DATA_OUT", Direction::Out},
    {Owner::MicroSD, "CLK", Direction::Out},
    {Owner::MicroSD, "CMD", Direction::InOut},
    {Owner::MicroSD, "D0", Direction::InOut},
    {Owner::MicroSD, "D1", Direction::InOut},
    {Owner::MicroSD, "D2", Direction::InOut},
    {Owner::MicroSD, "D3", Direction::InOut}
};
}
