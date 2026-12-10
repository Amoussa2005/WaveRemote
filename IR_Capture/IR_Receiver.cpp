
#include "IR_Receiver.h"
#include <IRremote.hpp>

void IRReceiverModule::begin(uint8_t pin) {

    receiverPin = pin;

    IrReceiver.begin(receiverPin, DISABLE_LED_FEEDBACK);

    Serial.println("IR receiver initialized.");
    Serial.print("Signal input: GPIO ");
    Serial.println(receiverPin);

    Serial.println("Point your remote at the receiver.");
    Serial.println("Press any button...");
}

void IRReceiverModule::update() {

    // Check whether an IR signal has been received
    if (IrReceiver.decode()) {

        Serial.println();
        Serial.println("========== IR SIGNAL ==========");

        // Display protocol, address, command and other information
        IrReceiver.printIRResultShort(&Serial);

        Serial.println();
        Serial.println("Raw timing data:");

        // Display the received signal timings
        IrReceiver.printIRResultRawFormatted(&Serial, true);

        Serial.println("================================");

        // Prepare receiver for the next signal
        IrReceiver.resume();
    }
}
