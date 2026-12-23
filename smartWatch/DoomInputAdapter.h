#pragma once

#include <Arduino.h>
#include <IDoomInput.h>

uint8_t getGameInput();

class DoomInputAdapter : public IDoomInput {

private:

    uint8_t actual = 0;
    uint8_t anterior = 0;

    uint8_t getBit(DoomButton button) {
        return 1U << static_cast<uint8_t>(button);
    }

public:

    void begin() override {
        actual = 0;
        anterior = 0;
    }

    void update() override {
        anterior = actual;
        actual = getGameInput();
    }

    bool down(DoomButton button) override {
        return (actual & getBit(button)) != 0;
    }

    bool pressed(DoomButton button) override {
        uint8_t bit = getBit(button);

        return (actual & bit) && !(anterior & bit);
    }

    bool released(DoomButton button) override {
        uint8_t bit = getBit(button);

        return !(actual & bit) && (anterior & bit);
    }
};