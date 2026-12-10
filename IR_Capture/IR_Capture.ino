
#include "IR_Receiver.h"

// ESP32 pin connected to the IR receiver OUT pin
#define IR_RECEIVE_PIN 27

IRReceiverModule irReceiver;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("          WaveRemote");
    Serial.println("          IR Capture");
    Serial.println("================================");

    irReceiver.begin(IR_RECEIVE_PIN);
}

void loop() {
    irReceiver.update();
}
