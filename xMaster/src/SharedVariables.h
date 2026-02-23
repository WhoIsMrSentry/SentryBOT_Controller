#ifndef SHARED_VARIABLES_H
#define SHARED_VARIABLES_H

#include <stdint.h>
#include <Arduino.h>
#include "src/OLED/OLEDScreen.h"

// ===================================
// TASK MANAGEMENT VARIABLES
// ===================================
// Used by: Master.ino → Logger task control
extern TaskHandle_t loggerTaskHandle;
extern bool loggerTaskRunning;

// ===================================
// NRF24 PACKET STRUCTURES
// ===================================
// Data flow: Master → Slave via NRF24 radio

// Packet 1: Joystick controls → Slave motor control
struct __attribute__((packed)) MasterPacket1 {
  int8_t  Rstick_X;  // Right stick X-axis
  int8_t  Rstick_Y;  // Right stick Y-axis
  uint8_t R2;        // R2 button state
  uint16_t Buttons;  // Button bitmask
};

// Data flow: Slave → Master via NRF24 radio

// Packet 1: System status → Master monitoring
struct __attribute__((packed)) SlavePacket2 {
  uint8_t CarBatteryPercentage; // Battery level
  uint32_t WorkingTime;         // Slave timestamp
};

// ===================================
// NRF24 COMMUNICATION VARIABLES
// ===================================
// Used by: NRF task → Logger task (statistics)
extern volatile uint16_t txSuccessCount; // Successful transmissions
extern volatile uint16_t txFailureCount; // Failed transmissions
extern volatile uint16_t rxCount;        // Received packets

// Reliability/ACK statistics (Master side)
extern volatile uint16_t txRetriesCount; // Number of retries performed
extern volatile uint16_t txAckFailures;  // Number of ACK failures (NACK/timeout)
extern volatile uint8_t  lastAckSeq;     // Last ACK sequence received
extern volatile uint8_t  lastAckStatus;  // Last ACK status (0=OK,1=CRC/ERR)

// Used by: NRF task ↔ Logger task (data exchange)
extern MasterPacket1 masterPkt1; // Outgoing control data
extern SlavePacket2 slavePkt2;   // Incoming status data

// ===================================
// BLE COMMUNICATION VARIABLES
// ===================================
// Used by: BLE task → Other tasks (connection status)
extern bool deviceConnected; // BLE device connection state

// ===================================
// INPUT + MENU STATE
// ===================================
struct InputState {
  int16_t joyX;
  int16_t joyY;
  bool joyPressed;

  bool dpadUp;
  bool dpadDown;
  bool dpadLeft;
  bool dpadRight;
  bool dpadCenter;

  bool sideBtn1;
  bool sideBtn2;

  bool trigger;
  bool motorSw1;
  bool motorSw2;
};

enum MenuPage : uint8_t {
  MENU_STATUS = 0,
  MENU_MAIN = 1,
  MENU_SETTINGS = 2,
  MENU_INPUTS = 3,
  MENU_MOTOR = 4
};

struct MenuState {
  MenuPage page;
  uint8_t selection;
  bool motorArmed;
};

enum ButtonBits : uint16_t {
  BTN_JOY       = 1 << 0,
  BTN_DPAD_UP   = 1 << 1,
  BTN_DPAD_DOWN = 1 << 2,
  BTN_DPAD_LEFT = 1 << 3,
  BTN_DPAD_RIGHT= 1 << 4,
  BTN_DPAD_C    = 1 << 5,
  BTN_SIDE1     = 1 << 6,
  BTN_SIDE2     = 1 << 7,
  BTN_TRIGGER   = 1 << 8,
  BTN_MOTOR1    = 1 << 9,
  BTN_MOTOR2    = 1 << 10
};

extern volatile InputState inputState;
extern volatile MenuState menuState;
extern portMUX_TYPE inputMux;
extern portMUX_TYPE menuMux;

#endif // SHARED_VARIABLES_H
