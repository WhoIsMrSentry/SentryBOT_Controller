# SentryBOT Controller

ESP32-based controller (xMaster) and receiver (Slave) for a SentryBOT-style project.
The master reads inputs, updates an OLED UI, and exchanges packets over NRF24L01.
The slave receives control packets and sends back telemetry.

## Repository layout

- xMaster/
	- xMaster.ino: task startup and serial debug toggle
	- NRF24.ino: NRF24 transmit/receive and stats
	- BLE.ino: BLE GATT server
	- OLED.ino: OLED menu/status rendering
	- Input.ino: GPIO input scanning + menu actions
	- src/SharedVariables.*: shared state and packet structs
	- src/OLED/: OLED data + bitmaps
- Slave/
	- Slave.ino: task startup and serial debug toggle
	- vTask1NRF24.ino: NRF24 receive/transmit
	- vTask3Logger.ino: serial status logging

## Hardware notes (xMaster)

### NRF24L01 (VSPI)
- MOSI: 23
- MISO: 19
- SCK: 18
- IRQ: 4
- CE: 5
- CSN: 17

### OLED (I2C)
- SDA: 21
- SCL: 22

### Inputs
- Joystick: X=32, Y=33, SW=25
- 5D: Up=14, Down=27, Left=26, Right=16, Center=13, Side1=34, Side2=35
- Trigger: 4
- Motor switches: 36, 39

GPIO34-39 are input-only and require external pull-ups.

## Radio settings

- Channel: 100
- Data rate: 250 Kbps
- Address (Master RX): "UST01"
- Address (Master TX): "ALT01"

## Dependencies

- ESP32 Arduino core
- RF24 library
- U8g2 library
- ESP32 BLE (Arduino core)
- rtosSerial library

## Build and flash

1. Install the ESP32 board package in Arduino IDE or PlatformIO.
2. Install the dependencies listed above.
3. Open xMaster/xMaster.ino and flash to the controller board.
4. Open Slave/Slave.ino and flash to the receiver board.

## Runtime notes

- Serial command "debug" toggles the logger task on both master and slave.
- The master uses FreeRTOS tasks for NRF24, BLE, OLED, and input handling.