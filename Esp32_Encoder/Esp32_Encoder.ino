#include <Arduino.h>

#include "Button_Manager.h"
#include "Command_Manager.h"
#include "IR_Encoder.h"

// =====================================================
// WAVREMOTE - ESP32 NEC IR ENCODER USING LEDC
// =====================================================

// LEDC carrier output. Connect GPIO25 through the existing
// base resistor to the NPN transistor driver.
static constexpr uint8_t IR_LED_DRIVER_PIN = 25;

// Pushbuttons: each button connects its GPIO to GND.
static constexpr uint8_t POWER_BUTTON_PIN       = 13;
static constexpr uint8_t VOLUME_UP_BUTTON_PIN   = 14;
static constexpr uint8_t VOLUME_DOWN_BUTTON_PIN = 26;

// =====================================================
// MODULE OBJECTS
// =====================================================

static ButtonManager buttonManager;
static CommandManager commandManager;
static IREncoder irEncoder;

// =====================================================
// IR TRANSMISSION
// =====================================================

static void transmitCommand(ButtonID button, bool isRepeat) {
    NECCommand command;

    if (!commandManager.getCommand(button, command)) {
        return;
    }

    // A held volume button sends the standard NEC repeat frame.
    if (isRepeat) {
        if (command.repeatable) {
            irEncoder.sendRepeat();
        }
        return;
    }

    Serial.println();
    Serial.println("========== IR TRANSMISSION ==========");
    Serial.print("Button: ");
    Serial.println(command.name);
    Serial.print("Address: 0x");
    Serial.println(command.address, HEX);
    Serial.print("Command: 0x");
    Serial.println(command.command, HEX);
    Serial.print("Carrier frequency (configured): ");
    Serial.print(irEncoder.getCarrierFrequency());
    Serial.println(" Hz");
    Serial.println("=====================================");

    if (!irEncoder.sendNEC(command)) {
        Serial.println("ERROR: LEDC transmitter is not ready.");
        return;
    }

    Serial.println("Transmission completed.");
}

// =====================================================
// SERIAL COMMANDS
// =====================================================

static void processSerialCommand(char input) {
    switch (input) {
        case '1':
            transmitCommand(BUTTON_POWER, false);
            break;

        case '2':
            transmitCommand(BUTTON_VOLUME_UP, false);
            break;

        case '3':
            transmitCommand(BUTTON_VOLUME_DOWN, false);
            break;

        default:
            break;
    }
}

// =====================================================
// SETUP
// =====================================================

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("=================================");
    Serial.println("          WaveRemote");
    Serial.println("     ESP32 LEDC IR Encoder");
    Serial.println("=================================");

    // Initialize the 38 kHz LEDC carrier on GPIO25.
    if (!irEncoder.begin(IR_LED_DRIVER_PIN)) {
        Serial.println("FATAL: Could not initialize LEDC on GPIO25.");
        Serial.println("Check that Arduino-ESP32 core 3.x is installed.");
        while (true) {
            delay(1000);
        }
    }

    Serial.print("LEDC carrier configured: ");
    Serial.print(irEncoder.getCarrierFrequency());
    Serial.println(" Hz");
    Serial.println("Carrier duty cycle: approximately 33.3%");

    // Initialize POWER, VOLUME UP and VOLUME DOWN buttons.
    buttonManager.begin(
        POWER_BUTTON_PIN,
        VOLUME_UP_BUTTON_PIN,
        VOLUME_DOWN_BUTTON_PIN
    );

    Serial.println();
    Serial.println("===== PIN CONFIGURATION =====");
    Serial.println("GPIO25 : LEDC 38 kHz carrier -> transistor driver");
    Serial.println("GPIO13 : POWER button");
    Serial.println("GPIO14 : VOLUME UP button");
    Serial.println("GPIO26 : VOLUME DOWN button");

    Serial.println();
    Serial.println("===== SERIAL COMMANDS =====");
    Serial.println("1 : POWER");
    Serial.println("2 : VOLUME UP");
    Serial.println("3 : VOLUME DOWN");
    Serial.println();
    Serial.println("Ready to transmit.");
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {
    ButtonEvent event;

    // Handle physical button presses and volume hold repeats.
    if (buttonManager.update(event)) {
        transmitCommand(event.button, event.isRepeat);
    }

    // Serial Monitor test commands: 1, 2 or 3.
    while (Serial.available() > 0) {
        processSerialCommand((char)Serial.read());
    }
}
