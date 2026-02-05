#include <SPI.h>
#include <RF24.h>
#include <Preferences.h>

// ----- VSPI configuration -----
// MOSI = 23, MISO = 19, SCK = 18, IRQ = 4

// ----- Radio configuration -----
#define CE_PIN 5
#define CSN_PIN 17
RF24 radio(CE_PIN, CSN_PIN);
#define RADIO_CHANNEL 100
#define RADIO_HZ 50
#define PA_LEVEL RF24_PA_HIGH

// ----- Addresses -----
// (As on the master side, only the first 5 bytes are used.)
const uint8_t slaveAddress[6]  = "ALT01"; // used for RX
const uint8_t masterAddress[6] = "UST01"; // used for TX

// ----- Packet definitions -----
// Packets received from Master:
struct __attribute__((packed)) MasterPacket1 {
  int8_t  Rstick_X;
  int8_t  Rstick_Y;
  uint8_t R2;
  uint16_t Buttons;
};

// Slave packets to be sent:
struct __attribute__((packed)) SlavePacket2 {
  uint8_t CarBatteryPercentage;
  uint32_t WorkingTime;
};

// ----- Communication counters -----
volatile uint16_t txSuccessCount = 0;
volatile uint16_t txFailureCount = 0;
volatile uint16_t rxCount        = 0;

// Global variables for last packet content
MasterPacket1 masterPkt1;
SlavePacket2  slavePkt2;

void simulateSlavePacket2(uint8_t seq) {
  slavePkt2.CarBatteryPercentage = 100 - seq;
  slavePkt2.WorkingTime = xTaskGetTickCount();
}

// ----- Receive Master Packets -----
void slaveReceive() {
  while (!radio.available()) {
    vTaskDelay(1);
  }
  uint8_t payloadSize = radio.getDynamicPayloadSize();
  if (payloadSize == sizeof(masterPkt1)) {
    radio.read(&masterPkt1, payloadSize);
    rxCount++;
  } else {
    radio.flush_rx();
  }
  // Process second packet:
  while (!radio.available()) {
    vTaskDelay(1);
  }
  payloadSize = radio.getDynamicPayloadSize();
  if (payloadSize == sizeof(masterPkt1)) {
    radio.read(&masterPkt1, payloadSize);
    rxCount++;
  } else {
    radio.flush_rx();
  }
}

// ----- Transmit Slave Packets -----
// (Using the blocking radio.write() call.)
void slaveTransmit() {
  radio.stopListening();
  radio.flush_tx();

  static uint8_t seq = 0;
  
  // Build and send Slave Packet (Battery/Time)
  simulateSlavePacket2(seq);
  if (radio.write(&slavePkt2, sizeof(slavePkt2))) {
    txSuccessCount++;
  } else {
    txFailureCount++;
  }
  
  seq++;
  radio.startListening();
}

void vNRFSetup() {
  Serial.println(F("MASTER Init..."));
  if (!radio.begin()){
    Serial.println(F("Radio error!"));
    while (1) { vTaskDelay(pdMS_TO_TICKS(100)); }
  }
  radio.setPALevel(PA_LEVEL);
  radio.setDataRate(RF24_250KBPS);
  radio.enableDynamicPayloads();
  radio.setAutoAck(false);
  radio.openReadingPipe(1, slaveAddress);
  radio.openWritingPipe(masterAddress);
  radio.setChannel(RADIO_CHANNEL);
  radio.startListening();
}

void vNRFTask(void *pvParameters) {
  vNRFSetup();

  int hz_period = 1000 / RADIO_HZ;
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(hz_period);
  
  for (;;) {
    
    slaveReceive();

    slaveTransmit();

    vTaskDelayUntil(&xLastWakeTime, period);
  }
}