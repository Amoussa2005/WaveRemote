#include "Button_Manager.h"

// Mechanical button debounce.
static constexpr unsigned long DEBOUNCE_MS = 70;

// NEC repeat frames are normally sent at about 110 ms frame-start intervals.
static constexpr unsigned long FIRST_REPEAT_MS = 108;
static constexpr unsigned long REPEAT_INTERVAL_MS = 108;

static bool supportsRepeat(ButtonID id) {
    return id == BUTTON_VOLUME_UP || id == BUTTON_VOLUME_DOWN;
}

void ButtonManager::begin(
    uint8_t powerPin,
    uint8_t volumeUpPin,
    uint8_t volumeDownPin
) {
    const uint8_t pins[BUTTON_COUNT] = {
        powerPin,
        volumeUpPin,
        volumeDownPin
    };

    const ButtonID ids[BUTTON_COUNT] = {
        BUTTON_POWER,
        BUTTON_VOLUME_UP,
        BUTTON_VOLUME_DOWN
    };

    const unsigned long now = millis();

    for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
        buttons[i].pin = pins[i];
        buttons[i].id = ids[i];

        pinMode(pins[i], INPUT_PULLUP);

        const bool pressed = (digitalRead(pins[i]) == LOW);
        buttons[i].lastRawPressed = pressed;
        buttons[i].stablePressed = pressed;
        buttons[i].lastDebounceChangeMs = now;
        buttons[i].pressedAtMs = 0;
        buttons[i].lastRepeatAtMs = 0;
    }
}

bool ButtonManager::update(ButtonEvent &event) {
    event.button = BUTTON_NONE;
    event.isRepeat = false;

    const unsigned long now = millis();

    for (uint8_t i = 0; i < BUTTON_COUNT; i++) {
        ButtonState &button = buttons[i];
        const bool rawPressed = (digitalRead(button.pin) == LOW);

        if (rawPressed != button.lastRawPressed) {
            button.lastRawPressed = rawPressed;
            button.lastDebounceChangeMs = now;
        }

        // Accept a raw state only after it has remained unchanged for DEBOUNCE_MS.
        if ((now - button.lastDebounceChangeMs) >= DEBOUNCE_MS &&
            rawPressed != button.stablePressed) {

            button.stablePressed = rawPressed;

            if (button.stablePressed) {
                // A new press produces one full NEC frame.
                button.pressedAtMs = now;
                button.lastRepeatAtMs = now;
                event.button = button.id;
                event.isRepeat = false;
                return true;
            }

            // Release cancels all further repeats.
            button.pressedAtMs = 0;
            button.lastRepeatAtMs = 0;
        }

        // Holding volume buttons sends NEC repeat frames.
        if (button.stablePressed && supportsRepeat(button.id)) {
            if ((now - button.pressedAtMs) >= FIRST_REPEAT_MS &&
                (now - button.lastRepeatAtMs) >= REPEAT_INTERVAL_MS) {

                button.lastRepeatAtMs = now;
                event.button = button.id;
                event.isRepeat = true;
                return true;
            }
        }
    }

    return false;
}
