# CAN Based Automotive Dashboard System

A multi-ECU embedded system written in **embedded C** for the **PIC18F4580** microcontroller. Three ECUs share data over a **CAN (Controller Area Network) bus** to simulate how a vehicle's electronics work together. Two sensor ECUs read driver inputs (speed, gear, RPM, indicators) and transmit them over CAN. A dashboard ECU receives the messages and shows live vehicle data on a 16x2 character LCD.

## Overview

In a real vehicle, sensing, control and display are handled by separate electronic control units that exchange data over a shared bus instead of point-to-point wiring. This project reproduces that architecture on a small scale.

| ECU | Role | Inputs | Output |
|-----|------|--------|--------|
| **ECU1** | Speed and gear sensing | Speed potentiometer (ADC), gear switches (matrix keypad) | Sends speed and gear over CAN |
| **ECU2** | RPM and indicator sensing | RPM potentiometer (ADC), indicator switches (digital keypad) | Sends RPM and indicator state over CAN |
| **ECU3** | Dashboard (display) | CAN messages from ECU1 and ECU2 | Shows speed, gear, RPM and indicator on the CLCD |

## System Architecture

```
 ┌───────────────────┐                         ┌───────────────────┐
 │       ECU1        │                         │       ECU2        │
 │  Speed  +  Gear   │                         │  RPM + Indicator  │
 │ (ADC + matrix kp) │                         │ (ADC + digital kp)│
 └─────────┬─────────┘                         └─────────┬─────────┘
           │              CAN BUS (CANH / CANL)          │
           └───────────────────┬─────────────────────────┘
                               │
                     ┌─────────▼─────────┐
                     │       ECU3        │
                     │     Dashboard     │
                     │  16x2 CLCD output │
                     │ SPD | GEAR | RPM  │
                     │       | IND       │
                     └───────────────────┘
```

## How It Works

1. **Initialization**: each ECU configures its peripherals (ADC, keypad, CAN, and CLCD where used).
2. **Sensing**: ECU1 reads speed and gear, and ECU2 reads RPM and indicator state.
3. **Transmission**: each value is converted to ASCII, placed in a CAN frame with its own message ID, and sent on the bus about every 80 ms.
4. **Reception**: ECU3 reads each incoming frame, identifies it by message ID and decodes the payload.
5. **Display**: ECU3 writes the value to its field on the LCD. Indicator state is shown as `<--` (left), `-->` (right) or `OFF`.

## CAN Message Map

All frames use standard 11-bit identifiers. The payload is sent as ASCII characters.

| Message | ID | Sent by | Payload | Length |
|---------|----|---------|---------|--------|
| Speed | `0x10` | ECU1 | 2 ASCII digits, `00` to `99` | 2 |
| Gear | `0x20` | ECU1 | 2 characters: `ON`, `GN`, `G1` to `G5`, `GR`, `C_` | 2 |
| RPM | `0x30` | ECU2 | 4 ASCII digits plus terminator | 5 |
| Engine temperature | `0x40` | (reserved) | ID defined, not yet implemented | n/a |
| Indicator | `0x50` | ECU2 | 1 ASCII character: `0` off, `1` left, `2` right | 1 |

The IDs are defined in `msg_id.h`, which is the same in every ECU project.

## Features

- **Speed**: the speed potentiometer is read on ADC channel 4 and scaled to a 0 to 99 value.
- **Gear position**: states `ON`, `GN` (neutral), `G1` to `G5`, `GR` (reverse) and `C_` (collision). SW1 shifts the gear up, SW2 shifts down and SW3 triggers the collision state. Leaving collision returns to G1.
- **RPM**: the RPM potentiometer is read on ADC channel 4 and scaled to a value of up to about 5990 RPM.
- **Indicators**: SW1 selects the left indicator, SW3 selects the right indicator and SW2 turns the indicator off.
- **Switch handling**: keys use state-change detection, so one press registers once.
- **Modular drivers**: separate source and header files for ADC, CAN, CLCD, UART, keypads and SSD.

## Hardware

| Item | Details |
|------|---------|
| Microcontroller | PIC18F4580 (one per ECU) |
| Clock | 20 MHz |
| CAN | PIC18F4580 on-chip ECAN module, TX on RB2 and RX on RB3, with a CAN transceiver and bus wiring |
| Analog inputs | Potentiometers on ADC channel 4 (speed on ECU1, RPM on ECU2) |
| ECU1 input | 4x3 matrix keypad on PORTB |
| ECU2 input | Digital keypad switches on PORTC |
| ECU3 display | 16x2 character LCD, data on PORTD, control on RC0 to RC2 |

## Project Structure

Each ECU is a separate MPLAB X project. The folder names end in `.X` so MPLAB X recognizes them as projects.

```
CAN-Automotive-Dashboard-System/
├── ECU1.X/                    # Speed and gear node
│   ├── ecu1_main.c            # main loop
│   ├── ecu1_sensor.c/.h       # get_speed(), get_gear_pos()
│   ├── can.c/.h               # CAN init, transmit, receive
│   ├── adc.c/.h
│   ├── matrix_keypad.c/.h
│   ├── clcd.c/.h
│   ├── uart.c/.h
│   ├── msg_id.h               # CAN message IDs
│   └── nbproject/             # MPLAB X project files
├── ECU2.X/                    # RPM and indicator node
│   ├── ecu2_main.c            # main loop
│   ├── ecu2_sensor.c/.h       # get_rpm(), process_indicator()
│   ├── can.c/.h
│   ├── adc.c/.h
│   ├── digital_keypad.c/.h
│   ├── ssd_display.c/.h
│   ├── uart.c/.h
│   ├── msg_id.h
│   └── nbproject/
├── ECU3.X/                    # Dashboard node
│   ├── main.c                 # receive loop and LCD output
│   ├── can.c/.h
│   ├── clcd.c/.h
│   ├── message_handler.c/.h
│   ├── timer0.c/.h
│   ├── uart.c/.h
│   ├── msg_id.h
│   └── nbproject/
├── .gitignore
├── .gitattributes
├── LICENSE
└── README.md
```

## Build and Run

**Requirements**

- MPLAB X IDE
- XC8 compiler (the projects were built with XC8 v4.00 for the PIC18F4580)
- A programmer such as PICkit

**Steps**

1. Clone the repository: `git clone https://github.com/<your-username>/CAN-Automotive-Dashboard-System.git`
2. In MPLAB X, choose **File > Open Project** and open `ECU1.X`, `ECU2.X` and `ECU3.X`.
3. Build each project (the hex file is created in `dist/default/production/`).
4. Program each hex file onto its own PIC18F4580 board.
5. Connect the three boards on the CAN bus (CANH to CANH, CANL to CANL, with proper bus termination) and power them on.
6. Turn the potentiometers and press the switches on ECU1 and ECU2. The values update on the ECU3 display.

## Concepts Demonstrated

- CAN bus communication with message-ID-based frames
- Multi-ECU system design
- ADC interfacing and value scaling
- Matrix and digital keypad scanning with state-change detection
- Character LCD interfacing
- Modular, reusable embedded C

## Future Improvements

- Implement the engine temperature message (ID `0x40` is already reserved)
- Add hazard lights to the indicator logic
- Add CAN error handling and bus-off recovery
- Log CAN traffic over UART for debugging
- Add acceptance filters on ECU3 and use the message handler module

## Author

**Mallikarjun Bandai**

## License

This project is released under the MIT License. See [LICENSE](LICENSE) for details.
