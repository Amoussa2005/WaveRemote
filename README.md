# WaveRemote

An ESP32-based infrared remote control. WaveRemote captures the signals of an original TV remote, reproduces them with a custom NEC encoder, and verifies them with a decoder.

## Demo

[Watch the demo video](Images/Demo.mp4)

## How it works

The project has three steps, one folder for each:

1. **IR_Capture**: read the original remote and find its protocol, address and command codes.
2. **Esp32_Encoder**: send those codes from the ESP32 using a 38 kHz NEC signal.
3. **IR_Decoder**: receive the signal and check that the correct button is detected.

## Step 1: Capture the original remote

The `IR_Capture` sketch prints the protocol, address, command and raw timings of every button pressed.

![IR Capture output](Images/IR_Capture.png)

The codes found for the original remote (NEC protocol, address `0x04`):

| Button | Command |
|--------|---------|
| POWER | `0x08` |
| VOLUME UP | `0x02` |
| VOLUME DOWN | `0x03` |

## Step 2: Encode and transmit

The `Esp32_Encoder` sketch builds the NEC frame in software. The ESP32 LEDC hardware generates the 38 kHz carrier, which is switched on and off to form the marks and spaces. Holding a volume button sends NEC repeat frames.

| GPIO | Function |
|------|----------|
| 25 | IR LED driver (through a transistor) |
| 13 | POWER button |
| 14 | VOLUME UP button |
| 26 | VOLUME DOWN button |

Requires Arduino-ESP32 core 3.x.

## Step 3: Decode and verify

The `IR_Decoder` sketch receives the signal and prints the detected button, which confirms the encoder matches the original remote.

![IR Decoder output](Images/IR_Decoder.png)

## Project structure

- `IR_Capture/`: signal capture sketch
- `Esp32_Encoder/`: NEC transmitter sketch
- `IR_Decoder/`: receiver and decoder sketch
- `Images/`: screenshots and demo video

## Hardware

- ESP32 development board
- IR LED with NPN transistor and base resistor
- IR receiver module (HW-477), signal pin on GPIO 27
- 3 pushbuttons

## Software

- Arduino IDE
- Arduino-ESP32 core 3.x
- IRremote library (used by `IR_Capture` and `IR_Decoder`)

## Author

**Ali Moussa**

Electrical & Electronics Engineering student
