# ESP32-Based Trainer Kit for IoT and Embedded Systems

[![Firmware CI](https://github.com/KiboTheNeko/esp32-trainer-kit/actions/workflows/ci.yml/badge.svg)](https://github.com/KiboTheNeko/esp32-trainer-kit/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![PlatformIO](https://img.shields.io/badge/Build-PlatformIO-orange.svg)](https://platformio.org/)
[![Platform](https://img.shields.io/badge/MCU-ESP32%20%7C%20ESP8266-339933.svg)](https://www.espressif.com/)

An educational trainer board built around an ESP32 Dev Kit V1. An OLED menu, driven by four buttons, launches five self-contained lab exercises: sensors, actuators, analog output, Wi-Fi and ESP-NOW. A separate ESP8266 joystick remote drives the motor wirelessly.

| Main board | Menu | Remote |
|---|---|---|
| ![Main board](assets/Main%20Board.png) | ![Menu options](assets/Menu%20Options.png) | ![Remote](assets/Remote.png) |

## Features

| Menu entry | What it does | Hardware |
|---|---|---|
| **DHT11 + TCP** | Reads temperature and humidity every 2 s, shows them on the LCD and sends `T=..,H=..` to a TCP server | DHT11, Wi-Fi |
| **Ultrasonic LEDs** | Measures distance and shows it as an 8-LED bar graph (closer = more LEDs) | HC-SR04, 74HC595 |
| **Motor PWM** | Potentiometer sets DC motor speed through PWM | L298N, pot |
| **DAC Waveform** | Outputs a square or triangle wave on the DAC and plots it on the OLED (RIGHT toggles) | GPIO 25 DAC |
| **ESP-NOW Joystick** | The ESP8266 remote sends joystick data; X sets the speed, the button sets the direction | ESP8266 + joystick |

**Controls:** UP / DOWN move the cursor, RIGHT opens an entry, LEFT exits back to the menu.

## Repository layout

```
esp32-trainer-kit/
├── src/
│   ├── main_board/main.cpp   # ESP32 firmware (menu + 5 features)
│   └── remote/main.cpp       # ESP8266 joystick remote
├── include/
│   ├── protocol.h            # ESP-NOW packet shared by both boards
│   ├── trainer_logic.h       # Hardware-independent logic (unit tested)
│   ├── config.h              # Picks secrets.h, or the example placeholders
│   └── secrets.example.h     # Template for Wi-Fi / TCP / MAC settings
├── test/test_core/           # Unity tests, run on the host (pio test -e native)
├── tools/tcp_logger.py       # PC-side receiver for the DHT11 + TCP feature
├── Hardware/
│   ├── Schematic/Schematic.png
│   ├── PCB/PCB.png
│   └── Netlist/              # Main board and remote wiring
├── docs/                     # Full project report (PDF)
├── assets/                   # Photos
├── platformio.ini
└── .github/workflows/ci.yml  # Builds both boards and runs the tests
```

## Hardware

![Schematic](Hardware/Schematic/Schematic.png)

### Main board pinout (ESP32 Dev Kit V1)

| GPIO | Function | Connected to | Notes |
|---|---|---|---|
| 21 / 22 | I2C SDA / SCL | SSD1306 OLED (0x3C), 16x2 LCD (0x27) | Shared bus |
| 32 | Button UP | Tactile switch to GND | Active low, internal pull-up |
| 33 | Button DOWN | Tactile switch to GND | Active low |
| 19 | Button RIGHT | Tactile switch to GND | Enter |
| 26 | Button LEFT | Tactile switch to GND | Back / exit |
| 34 | ADC | Potentiometer wiper | Input only |
| 4 | DHT data | DHT11 | 10k pull-up to 3.3 V |
| 27 | TRIG | HC-SR04 | |
| 14 | ECHO | HC-SR04 | **1k/2k divider to 3.3 V** |
| 12 | ENA (PWM) | L298N | Motor speed |
| 13 / 15 | IN1 / IN2 | L298N | Motor direction |
| 25 | DAC | Waveform / buzzer output | |
| 23 / 18 / 5 | DATA / CLOCK / LATCH | 74HC595 SER / SRCLK / RCLK | QA–QH drive 8 LEDs via 220 Ω |

**Power:** 5 V rail feeds ESP32 VIN, the L298N, the LCD and the HC-SR04. The 3.3 V rail feeds the OLED, DHT11, potentiometer and 74HC595. All grounds are common.

### Remote pinout (ESP8266 NodeMCU)

| Pin | Connected to |
|---|---|
| A0 | Joystick VRx |
| GPIO 5 (D1) | Joystick SW (active low) |
| 3.3 V / GND | Joystick VCC / GND |

Full wiring notes are in [Hardware/Netlist](Hardware/Netlist).

## Build and flash

Requires [PlatformIO](https://platformio.org/install/cli) (CLI or the VS Code extension).

```bash
git clone https://github.com/KiboTheNeko/esp32-trainer-kit.git
cd esp32-trainer-kit

# 1. Configure Wi-Fi, TCP server and MAC addresses (this file is gitignored)
cp include/secrets.example.h include/secrets.h

# 2. Build and flash the main board
pio run -e esp32dev -t upload
pio device monitor -e esp32dev

# 3. Build and flash the remote
pio run -e esp8266_remote -t upload

# Run the unit tests on your PC (no board needed)
pio test -e native
```

### ESP-NOW pairing

1. Flash both boards once, then read each board's MAC from the serial monitor (or run `WiFi.macAddress()`).
2. Put the ESP8266's MAC in `ESP8266_MAC` and the ESP32's MAC in `ESP32_MAC` in `include/secrets.h`.
3. Re-flash both boards and open **ESP-NOW Joystick** from the menu.

Both boards share `include/protocol.h`, a packed 3-byte `JoyData` struct with a `static_assert`, so the ESP32 and the ESP8266 always agree on the packet layout.

### TCP logger

The **DHT11 + TCP** feature connects to `TCP_SERVER_IP:TCP_SERVER_PORT`. Run the receiver on that PC:

```bash
python3 tools/tcp_logger.py 9000
# 14:02:11  192.168.1.42  T=24.0,H=51.0
```

## Documentation

The full project report is in [docs/](docs/ESP32-Based%20Trainer%20Kit%20for%20IoT%20and%20Embedded%20Systems.pdf). AI tool usage is described in [AI_Declaration.md](AI_Declaration.md).

## Contributors

- [KiboTheNeko](https://github.com/KiboTheNeko): hardware design, firmware, report
- Claude Code (Anthropic): PlatformIO migration, tests, CI and documentation cleanup

## License

[MIT](LICENSE)
