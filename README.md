# RP2040 Car Controller

An educational project based on the RP2040-Zero microcontroller.

The main idea of this project is to use the RP2040 as the central controller of a small robotic car.

The controller receives commands from another [ESP32 controller](https://github.com/MarkAb167/esp32_car_controller/tree/main). These commands are encapsulated in a simple custom communication protocol and transmitted over UART through a physical wired connection.

The communication frame consists of 6 bytes: a 2-byte header, a 3-byte payload, and a 1-byte CRC-8 checksum.

```text
┌──────────┬──────────┬──────────┬──────────┬──────────┬──────────┐
│ Header 1 │ Header 2 │  Data 1  │  Data 2  │  Data 3  │  CRC-8   │
├──────────┼──────────┼──────────┼──────────┼──────────┼──────────┤
│  8 bits  │  8 bits  │  8 bits  │  8 bits  │  8 bits  │  8 bits  │
└──────────┴──────────┴──────────┴──────────┴──────────┴──────────┘
│◄────── Header ─────►│◄──────── Payload ──────────►│◄ Checksum ►│
│◄────────────────────── 6 bytes ───────────────────────────────►│
```

| Field | Size | Description |
|---|---|---|
| Header | 2 bytes | Marks the beginning of a frame |
| Payload | 3 bytes | Contains control data |
| CRC-8 | 1 byte | Detects transmission errors |

Currently, the project includes a basic implementation of incoming frame processing. The controller detects the frame header, reads the 3-byte payload, and calculates the checksum to verify data integrity.

The RP2040 parses the incoming data and controls the speed of each DC motor by adjusting the PWM duty cycle.

PWM (Pulse-Width Modulation) signals are used to control the motors through two DRV8833 motor drivers.

Several additional features are also planned, including an OLED display, RGB LEDs, and various sensors (such as temperature and humidity sensors).

As these features are implemented, their descriptions and documentation will be added to this repository. :)

