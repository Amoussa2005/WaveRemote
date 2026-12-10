#ifndef BUTTON_MANAGER_H
#define BUTTON_MANAGER_H

#include <Arduino.h>

// Physical controls supported by this encoder.
enum ButtonID : uint8_t {
    BUTTON_NONE = 0,
    BUTTON_POWER,
    BUTTON_VOLUME_UP,
    BUTTON_VOLUME_DOWN
};

struct ButtonEvent {
    ButtonID button;
    bool isRepeat;
};

class ButtonManager {
public:
    void begin(uint8_t powerPin, uint8_t volumeUpPin, uint8_t volumeDownPin);
    bool update(ButtonEvent &event);

private:
    struct ButtonState {
        uint8_t pin;
        ButtonID id;
        bool lastRawPressed;
        bool stablePressed;
        unsigned long lastDebounceChangeMs;
        unsigned long pressedAtMs;
        unsigned long lastRepeatAtMs;
    };

    static constexpr uint8_t BUTTON_COUNT = 3;
    ButtonState buttons[BUTTON_COUNT];
};

#endif
