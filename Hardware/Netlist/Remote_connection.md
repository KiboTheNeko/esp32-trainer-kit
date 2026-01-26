/* ============================================================
 REMOTE JOYSTICK NETLIST (ESP8266)
 ============================================================
 
 [POWER]
 - 3.3V Out -> Joystick VCC
 - GND      -> Joystick GND
 
 [INPUTS]
 - A0 (ADC0)      -> Joystick VRx (X-Axis Analog)
 - GPIO 05 (D1)   -> Joystick SW (Button - Active Low)
 
 [NOTE]
 - ESP-NOW does not require a physical wire between units.
 - Ensure the MAC Address in the ESP8266 code matches the ESP32's 
   physical address.
 ============================================================
*/
