/* ============================================================
 MAIN TRAINER KIT NETLIST (ESP32 Dev Kit V1)
 ============================================================
 
 [POWER DISTRIBUTION]
 - 5V Rail (External/USB) -> ESP32 VIN, L298N VCC, LCD VCC, HC-SR04 VCC
 - 3.3V Rail (Internal)   -> OLED VCC, DHT11 VCC, Potentiometer VCC, 74HC595 VCC
 - GND Rail (Common)      -> ALL components MUST share this ground
 
 [I2C BUS - SHARED]
 - GPIO 21 (SDA) -> OLED SDA, LCD SDA
 - GPIO 22 (SCL) -> OLED SCL, LCD SCL
 
 [USER INTERFACE - BUTTONS (Active Low)]
 - GPIO 32 (UP)    -> Tactile Switch to GND
 - GPIO 33 (DOWN)  -> Tactile Switch to GND
 - GPIO 19 (RIGHT) -> Tactile Switch to GND (Accept/Enter)
 - GPIO 26 (LEFT)  -> Tactile Switch to GND (Back/Exit)
 
 [ANALOG INPUTS]
 - GPIO 34 (POT)   -> Potentiometer Center Pin (Outer pins to 3.3V/GND)
 
 [SENSORS]
 - GPIO 04 (DHT)   -> DHT11 Data Pin (Requires 10k Pull-up to 3.3V)
 - GPIO 27 (TRIG)  -> HC-SR04 Trig Pin
 - GPIO 14 (ECHO)  -> HC-SR04 Echo Pin (CRITICAL: Use 1k/2k Voltage Divider to 3.3V)
 
 [ACTUATORS - MOTOR L298N]
 - GPIO 12 (ENA)   -> L298N Enable A (PWM Speed)
 - GPIO 13 (IN1)   -> L298N Input 1 (Direction)
 - GPIO 15 (IN2)   -> L298N Input 2 (Direction)
 
 [DAC / AUDIO]
 - GPIO 25 (DAC)   -> Output for Waveform graphics / Buzzer signal
 
 [SHIFT REGISTER - 74HC595 LEDS]
 - GPIO 23 (DATA)  -> Pin 14 (SER)
 - GPIO 18 (CLOCK) -> Pin 11 (SRCLK)
 - GPIO 05 (LATCH) -> Pin 12 (RCLK)
 - 74HC595 Pins QA-QH -> 8x LEDs through 220 Ohm resistors
 ============================================================
*/
