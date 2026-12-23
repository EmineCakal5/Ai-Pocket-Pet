// Convert terminal commands into timed events for the shared pet engine.
#include "engines/PersonalityEngine.hpp"
#include <iostream>
#include <sstream>
#include <string>

namespace {
constexpr unsigned lowBatteryPercent = 20;
constexpr unsigned fullBattery = 100;
constexpr std::uint32_t tapMs = 200;
constexpr std::uint32_t msPerSecond = 1000;

const char* moodName(Mood mood) {
    switch (mood) {
        case Mood::IDLE: return "IDLE";
        case Mood::HAPPY: return "HAPPY";
        case Mood::SAD: return "SAD";
        case Mood::SLEEPY: return "SLEEPY";
        case Mood::SURPRISED: return "SURPRISED";
        case Mood::AFFECTION: return "AFFECTION";
    }
    return "?";
}

void help() {
    std::cout << "  touch / long       Kısa / uzun dokun ve bırak\n"
                 "  press / release    Basılı tut / bırak\n"
                 "  face / lost        Yüz algıla / yüz kaybolsun\n"
                 "  sound              Ani ses\n"
                 "  battery 20         Pil yüzdesi (0-100)\n"
                 "  wait 2 / wait 50ms Sanal zamanı ilerlet\n"
                 "  status / help / quit\n";
}

bool number(const std::string& text, std::uint32_t limit, std::uint32_t& value) {
    if (text.empty()) return false;
    value = 0;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
        const unsigned digit = c - '0';
        if (value > (limit - digit) / 10) return false;
        value = value * 10 + digit;
    }
    return true;
}

bool duration(std::string text, std::uint32_t& ms) {
    if (text.size() >= 2 && text.compare(text.size() - 2, 2, "ms") == 0) {
        text.resize(text.size() - 2);
        return number(text, UINT32_MAX, ms);
    }
    std::uint32_t seconds;
    if (!number(text, UINT32_MAX / msPerSecond, seconds)) return false;
    ms = seconds * msPerSecond;
    return true;
}

int percent(float fraction) {
    return static_cast<int>(fraction * 100 + 0.5f);
}

class Simulator {
public:
    void status() const {
        const TouchFrame frame = engine_.touchFrame();
        std::cout << "\n" << pet_.name() << " | " << timeMs_ << " ms | Ruh hali "
                  << moodName(pet_.mood()) << " | İfade " << moodName(frame.expression)
                  << "\nMutluluk " << unsigned(pet_.happiness()) << " | Enerji "
                  << unsigned(pet_.energy()) << " | Sevgi " << unsigned(pet_.affection())
                  << " | Etkileşim " << pet_.interactionCount()
                  << "\nPil %" << battery_ << " | Yüz " << (face_ ? "var" : "yok")
                  << " | Dokunma " << (pressed_ ? "basılı" : "serbest")
                  << " | İlgisizlik " << engine_.inactiveMs() << " ms"
                  << "\nDokunma efekti | Göz açıklığı %" << percent(frame.eyeOpen)
                  << " | Gülümseme %" << percent(frame.smile)
                  << " | Kalpler %" << percent(frame.hearts) << "\n";
    }

    bool command(const std::string& cmd, const std::string& arg) {
        std::uint32_t value;
        if (cmd == "wait") {
            if (!duration(arg, value)) return false;
            advance(value);
        } else if (cmd == "battery") {
            if (!number(arg, fullBattery, value)) return false;
            battery_ = value;
            send(battery_ <= lowBatteryPercent ? EventType::LOW_BATTERY
                                               : EventType::BATTERY_RECOVERED);
        } else if (!arg.empty()) {
            return false;
        } else if (cmd == "press" || cmd == "touch" || cmd == "long") {
            if (pressed_) return false;
            pressed_ = true;
            send(EventType::TOUCH_START);
            if (cmd != "press") {
                advance(cmd == "touch" ? tapMs : TouchAnimation::longTouchMs);
                release();
            }
        } else if (cmd == "release") {
            if (!pressed_) return false;
            release();
        } else if (cmd == "face" || cmd == "lost") {
            face_ = cmd == "face";
            send(face_ ? EventType::FACE_DETECTED : EventType::FACE_LOST);
        } else if (cmd == "sound") {
            send(EventType::SOUND_DETECTED);
        } else if (cmd != "status") {
            return false;
        }
        return true;
    }

private:
    // Keep the session total visible across the engine's 32-bit clock wrap.
    std::uint32_t now() const { return static_cast<std::uint32_t>(timeMs_); }
    void send(EventType type) { engine_.handle({type, now()}); }
    void advance(std::uint32_t ms) {
        timeMs_ += ms;
        engine_.update(now());
    }
    void release() {
        send(EventType::TOUCH_END);
        pressed_ = false;
    }

    Pet pet_;
    PersonalityEngine engine_{pet_};
    std::uint64_t timeMs_ = 0;
    unsigned battery_ = fullBattery;
    bool pressed_ = false;
    bool face_ = false;
};
}  // namespace

int main() {
    Simulator simulator;
    std::cout << "AI-Pocket-Pet | Mimo\n";
    help();
    simulator.status();
    std::string line;
    while (std::cout << "\n> " && std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string cmd, arg, extra;
        if (!(input >> cmd)) continue;
        input >> arg;
        if (cmd == "quit" && arg.empty()) break;
        if (cmd == "help" && arg.empty()) {
            help();
            continue;
        }
        if ((input >> extra) || !simulator.command(cmd, arg)) {
            std::cout << "Hata: Komutu, değeri veya dokunma durumunu kontrol et. Yardım için help yaz.\n";
            continue;
        }
        simulator.status();
    }
}
