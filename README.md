This project was developed as part of a university Internet of Things (IoT) course.

# Arduino Smart Coffee Maker

An Arduino-based automatic coffee maker switch controller that uses a servo motor to physically operate the power switch of a coffee machine at a predefined time.

The system uses a DS1302 Real-Time Clock (RTC) module to keep track of the current time and an infrared (IR) receiver to allow manual activation using a remote control.

## Project Overview

The project automates the operation of a coffee machine by physically switching its power button using a servo motor.

The system has two operating modes:

- **Automatic mode:** The servo motor is activated at a predefined time once per day.
- **Manual mode:** The servo motor can be activated using an infrared remote control.

The DS1302 RTC module ensures accurate timekeeping, even when the Arduino is restarted.

## Features

- Automatic activation at a predefined time
- Manual activation using an IR remote control
- Real-time clock using the DS1302 module
- Servo motor control
- Daily execution limit to prevent repeated automatic activation
- Serial Monitor output for debugging and status information

## Hardware Components

- Arduino Uno
- DS1302 Real-Time Clock module
- 9g servo motor
- Infrared receiver
- Infrared remote control
- Connecting wires
- Coffee machine with a physical power switch

## Hardware Connections

| Component | Arduino Pin |
|---|---|
| Servo signal | D9 |
| IR receiver signal | D2 |
| DS1302 DAT (I/O) | D7 |
| DS1302 CLK (SCLK) | D6 |
| DS1302 RST (CE) | D8 |

## Wiring Diagram

### Circuit – Overview

![Hardware connection 1](circuit-1.png)
![Hardware connection 2](circuit-2.png)

## How It Works

1. The Arduino initializes the servo motor, RTC module and IR receiver.
2. The DS1302 module provides the current date and time.
3. The Arduino continuously checks for incoming IR signals.
4. When the configured remote control button is pressed, the servo motor performs a movement from 0° to 180° and then returns to 0°.
5. At the predefined time, the same movement is triggered automatically.
6. The system stores the last day of automatic execution to prevent multiple activations on the same day.

## Demonstration

Watch the project in operation:

[Project demonstration video](https://youtube.com/shorts/5OZpy7cwUkc?feature=share)

## Software Requirements

- Arduino IDE
- ThreeWire library
- Rtc by Makuna library
- Servo library
- IRremote library

## Installation

1. Clone or download this repository.
2. Install the required Arduino libraries.
3. Open `src/coffee_maker.ino` in Arduino IDE.
4. Connect the hardware according to the wiring table.
5. Upload the program to the Arduino Uno.
6. Adjust the automatic activation time in the source code.

## Configuration

The automatic activation time can be modified in the `loop()` function:

```cpp
if (now.Hour() == 19 &&
    now.Minute() == 53 &&
    lastDay != now.Day())
```

Change the hour and minute values to your preferred activation time.

The IR remote control button can also be changed by modifying the following condition:

```cpp
if (code == 0xF30CFF00)
```

## License

This project is available under the MIT License.
