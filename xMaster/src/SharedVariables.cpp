#include "SharedVariables.h"

// ===================================
// TASK MANAGEMENT VARIABLES DEFINITION
// ===================================
// Used by: Master.ino → Logger task control
TaskHandle_t loggerTaskHandle = NULL;
bool loggerTaskRunning = true;

// ===================================
// NRF24 COMMUNICATION VARIABLES DEFINITION
// ===================================
// Used by: NRF task → Logger task (statistics)
volatile uint16_t txSuccessCount = 0; // Successful transmissions
volatile uint16_t txFailureCount = 0; // Failed transmissions
volatile uint16_t rxCount = 0;        // Received packets

// Used by: NRF task ↔ Logger task (data exchange)
MasterPacket1 masterPkt1; // Outgoing control data
SlavePacket2 slavePkt2;   // Incoming status data

// ===================================
// BLE COMMUNICATION VARIABLES DEFINITION
// ===================================
// Used by: BLE task → Other tasks (connection status)
bool deviceConnected = false;

// ===================================
// INPUT + MENU STATE DEFINITION
// ===================================
volatile InputState inputState = {
	2048,
	2048,
	false,
	false,
	false,
	false,
	false,
	false,
	false,
	false,
	false,
	false,
	false
};

volatile MenuState menuState = {
	MENU_STATUS,
	0,
	false
};

portMUX_TYPE inputMux = portMUX_INITIALIZER_UNLOCKED;
portMUX_TYPE menuMux = portMUX_INITIALIZER_UNLOCKED;
