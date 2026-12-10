
#ifndef IR_RECEIVER_H
#define IR_RECEIVER_H

#include <Arduino.h>

class IRReceiverModule {
public:

    // Initialize the IR receiver
    void begin(uint8_t pin);

    // Check for and process received signals
    void update();

private:

    uint8_t receiverPin;
};

#endif
