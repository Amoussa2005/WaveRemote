
#include <IRremote.hpp>
#include "Protocol_Decoder.h"

// HW-477 receiver signal pin
#define IR_RECEIVE_PIN 27

void setup() {

    Serial.begin(115200);

    // Initialize IR receiver
    IrReceiver.begin(IR_RECEIVE_PIN, DISABLE_LED_FEEDBACK);

    Serial.println();
    Serial.println("================================");
    Serial.println("         WaveRemote");
    Serial.println("         IR Decoder");
    Serial.println("================================");

    Serial.println("Waiting for remote commands...");
}


void loop() {

    // Check whether an IR signal was received
    if (IrReceiver.decode()) {

        // Extract received information
        auto protocol = IrReceiver.decodedIRData.protocol;

        uint16_t address =
            IrReceiver.decodedIRData.address;

        uint16_t command =
            IrReceiver.decodedIRData.command;

        // Check whether the protocol is NEC
        bool isNEC = (protocol == NEC);

        // Decode the received command
        RemoteCommand receivedCommand =
            decodeCommand(isNEC, address, command);

        // Display received information
        Serial.println("--------------------------------");

        Serial.print("Address: 0x");
        Serial.println(address, HEX);

        Serial.print("Command: 0x");
        Serial.println(command, HEX);

        Serial.print("Button: ");
        Serial.println(getCommandName(receivedCommand));

        Serial.println("--------------------------------");

        // Prepare receiver for next signal
        IrReceiver.resume();
    }
}
