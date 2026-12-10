Turns the ESP32 into an NEC IR remote (POWER, VOLUME UP, VOLUME DOWN). The 38 kHz carrier comes from LEDC and is switched on and off to form the NEC frame.

- `Button_Manager`: reads and debounces the buttons, handles hold-repeat
- `Command_Manager`: maps each button to its NEC address/command
- `IR_Encoder`: builds the NEC frame and repeat frame

Pins: GPIO 25 = IR LED driver, GPIO 13 / 14 / 26 = POWER / VOL+ / VOL- buttons.
Requires Arduino-ESP32 core 3.x.