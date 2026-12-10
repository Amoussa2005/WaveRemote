#ifndef IR_ENCODER_H
#define IR_ENCODER_H

#include <Arduino.h>
#include "Command_Manager.h"

class IREncoder {
public:
    // Attach LEDC PWM to the selected output pin.
    bool begin(uint8_t carrierPin);

    // Send a complete 32-bit standard NEC frame.
    bool sendNEC(const NECCommand &command);

    // Send the standard NEC hold/repeat frame.
    bool sendRepeat();

    bool isReady() const;
    uint32_t getCarrierFrequency() const;

private:
    static constexpr uint32_t CARRIER_HZ = 38000;
    static constexpr uint8_t PWM_RESOLUTION_BITS = 8;
    // 85/255 ~= 33.3% duty cycle.
    static constexpr uint32_t CARRIER_DUTY = 85;

    uint8_t carrierPin = 0;
    bool ready = false;

    void carrierOn();
    void carrierOff();
    void sendMark(uint32_t durationUs);
    void sendSpace(uint32_t durationUs);
};

#endif
