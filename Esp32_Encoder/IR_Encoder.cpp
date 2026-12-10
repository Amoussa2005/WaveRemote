#include "IR_Encoder.h"

// Standard NEC timings (microseconds).
static constexpr uint32_t NEC_HEADER_MARK_US  = 9000;
static constexpr uint32_t NEC_HEADER_SPACE_US = 4500;
static constexpr uint32_t NEC_BIT_MARK_US     = 560;
static constexpr uint32_t NEC_ZERO_SPACE_US   = 560;
static constexpr uint32_t NEC_ONE_SPACE_US    = 1690;
static constexpr uint32_t NEC_STOP_MARK_US    = 560;

// Standard NEC repeat-frame timings.
static constexpr uint32_t NEC_REPEAT_MARK_US  = 9000;
static constexpr uint32_t NEC_REPEAT_SPACE_US = 2250;
static constexpr uint32_t NEC_REPEAT_STOP_US  = 560;

bool IREncoder::begin(uint8_t pin) {
    carrierPin = pin;
    ready = false;

    // Keep the output low before attaching the LEDC peripheral.
    pinMode(carrierPin, OUTPUT);
    digitalWrite(carrierPin, LOW);

    // Arduino-ESP32 core 3.x pin-based LEDC API.
    // The peripheral generates the 38 kHz carrier in hardware;
    // software only gates its duty cycle for NEC marks and spaces.
    if (!ledcAttach(carrierPin, CARRIER_HZ, PWM_RESOLUTION_BITS)) {
        digitalWrite(carrierPin, LOW);
        return false;
    }

    ledcWrite(carrierPin, 0);
    ready = true;
    return true;
}

bool IREncoder::isReady() const {
    return ready;
}

uint32_t IREncoder::getCarrierFrequency() const {
    if (!ready) return 0;
    return CARRIER_HZ;
}

void IREncoder::carrierOn() {
    if (ready) {
        ledcWrite(carrierPin, CARRIER_DUTY);
    }
}

void IREncoder::carrierOff() {
    if (ready) {
        ledcWrite(carrierPin, 0);
    }
}

void IREncoder::sendMark(uint32_t durationUs) {
    carrierOn();
    delayMicroseconds(durationUs);
    carrierOff();
}

void IREncoder::sendSpace(uint32_t durationUs) {
    carrierOff();
    delayMicroseconds(durationUs);
}

bool IREncoder::sendNEC(const NECCommand &command) {
    if (!ready) return false;

    const uint8_t invertedAddress = (uint8_t)~command.address;
    const uint8_t invertedCommand = (uint8_t)~command.command;

    // Standard NEC byte order, transmitted LSB first:
    // address, inverse address, command, inverse command.
    const uint32_t frame =
        ((uint32_t)command.address) |
        ((uint32_t)invertedAddress << 8) |
        ((uint32_t)command.command << 16) |
        ((uint32_t)invertedCommand << 24);

    // Header.
    sendMark(NEC_HEADER_MARK_US);
    sendSpace(NEC_HEADER_SPACE_US);

    // 32 data bits, least-significant bit first.
    for (uint8_t bit = 0; bit < 32; bit++) {
        sendMark(NEC_BIT_MARK_US);

        if (frame & (1UL << bit)) {
            sendSpace(NEC_ONE_SPACE_US);
        } else {
            sendSpace(NEC_ZERO_SPACE_US);
        }
    }

    // Final stop mark.
    sendMark(NEC_STOP_MARK_US);
    carrierOff();

    return true;
}

bool IREncoder::sendRepeat() {
    if (!ready) return false;

    sendMark(NEC_REPEAT_MARK_US);
    sendSpace(NEC_REPEAT_SPACE_US);
    sendMark(NEC_REPEAT_STOP_US);
    carrierOff();

    return true;
}
