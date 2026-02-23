#include <rtosSerial.h>
#include <SPI.h>
#include <RF24.h>
#include <Preferences.h>
#include "src/SharedVariables.h"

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
// (Note: Although we declare 6-byte arrays, the RF24 library uses the first 5 bytes by default.)
const uint8_t masterAddress[6] = "UST01"; // used for RX
const uint8_t slaveAddress[6]  = "ALT01"; // used for TX

static int8_t mapAxis(int16_t value) {
  const int16_t center = 2048;
  const int16_t deadzone = 120;
  int16_t delta = value - center;

  if (abs(delta) < deadzone) {
    return 0;
  }

  int32_t mapped = map(delta, -2048, 2047, -127, 127);
  if (mapped > 127) mapped = 127;
  if (mapped < -127) mapped = -127;
  return (int8_t)mapped;
}

static uint16_t buildButtonMask(const InputState &input) {
  uint16_t mask = 0;
  if (input.joyPressed) mask |= BTN_JOY;
  if (input.dpadUp) mask |= BTN_DPAD_UP;
  if (input.dpadDown) mask |= BTN_DPAD_DOWN;
  if (input.dpadLeft) mask |= BTN_DPAD_LEFT;
  if (input.dpadRight) mask |= BTN_DPAD_RIGHT;
  if (input.dpadCenter) mask |= BTN_DPAD_C;
  if (input.sideBtn1) mask |= BTN_SIDE1;
  if (input.sideBtn2) mask |= BTN_SIDE2;
  if (input.trigger) mask |= BTN_TRIGGER;
  if (input.motorSw1) mask |= BTN_MOTOR1;
  if (input.motorSw2) mask |= BTN_MOTOR2;
  return mask;
}

// ----- Transmit Master Packets -----
void masterTransmit() {
  // Framed send with seq + payload + crc16 and basic ACK+retry handling
  radio.stopListening();
  radio.flush_tx();

  InputState localInput;
  portENTER_CRITICAL(&inputMux);
  localInput = inputState;
  portEXIT_CRITICAL(&inputMux);

  masterPkt1.Rstick_X = mapAxis(localInput.joyX);
  masterPkt1.Rstick_Y = mapAxis(localInput.joyY);
  masterPkt1.R2 = localInput.trigger ? 1 : 0;
  masterPkt1.Buttons = buildButtonMask(localInput);

  // Build framed buffer: [seq:1][payload][crc_lo][crc_hi]
  static uint8_t seq = 1;
  const uint8_t payloadSize = sizeof(masterPkt1);
  const uint8_t frameSize = 1 + payloadSize + 2;
  uint8_t frame[1 + sizeof(masterPkt1) + 2];
  frame[0] = seq;
  memcpy(frame + 1, &masterPkt1, payloadSize);

  // CRC16/CCITT-FALSE implementation
  auto crc16 = [&](const uint8_t *data, size_t len)->uint16_t{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i){
      crc ^= (uint16_t)data[i] << 8;
      for (uint8_t j = 0; j < 8; ++j){
        if (crc & 0x8000) crc = (crc << 1) ^ 0x1021;
        else crc <<= 1;
      }
    }
    return crc;
  };

  uint16_t c = crc16(frame, 1 + payloadSize);
  frame[1 + payloadSize] = (uint8_t)(c & 0xFF);
  frame[1 + payloadSize + 1] = (uint8_t)((c >> 8) & 0xFF);

  const uint8_t MAX_RETRIES = 3;
  const uint16_t ACK_TIMEOUT_MS = 30;
  bool sentOk = false;

  for (uint8_t attempt = 0; attempt <= MAX_RETRIES; ++attempt){
    if (radio.write(frame, frameSize)){
      // Wait for ACK from slave
      radio.startListening();
      uint32_t t0 = millis();
      bool gotAck = false;
      while (millis() - t0 < ACK_TIMEOUT_MS){
        if (radio.available()){
          uint8_t pl = radio.getDynamicPayloadSize();
          if (pl >= 6){
            uint8_t ackBuf[6];
            radio.read(ackBuf, 6);
            // verify ack crc
            uint16_t rxCrc = (uint16_t)ackBuf[4] | ((uint16_t)ackBuf[5] << 8);
            // compute crc over first 4 bytes
            uint16_t calc = crc16(ackBuf, 4);
            if (calc == rxCrc){
              uint8_t ackSeq = ackBuf[0];
              uint8_t rxX = ackBuf[1];
              uint8_t rxY = ackBuf[2];
              uint8_t status = ackBuf[3];
              lastAckSeq = ackSeq;
              lastAckStatus = status;
              if (ackSeq == seq && status == 0){
                txSuccessCount++;
                gotAck = true; sentOk = true; break;
              } else {
                txAckFailures++;
                gotAck = true; break; // NACK or seq mismatch
              }
            } else {
              // corrupt ACK
              txAckFailures++;
              gotAck = true; break;
            }
          } else {
            radio.flush_rx();
          }
        }
      }
      if (gotAck) break; // stop retrying
    } else {
      // radio.write failed
      txFailureCount++;
    }
    // Retry logic
    txRetriesCount++;
    // small backoff
    delay(5 + attempt * 5);
    radio.stopListening();
  }

  if (!sentOk){
    // final failure
    txFailureCount++;
  }

  // advance seq (non-zero)
  seq = (seq == 255) ? 1 : (seq + 1);
}

// ----- Receive Slave Packets -----
void masterReceive() {
  if (radio.available()) {
    uint8_t payloadSize = radio.getDynamicPayloadSize();
    if (payloadSize == sizeof(slavePkt2)) {
      radio.read(&slavePkt2, payloadSize);
      rxCount++;
    } else {
      radio.flush_rx();
    }

    // Process any additional packets that might be waiting
    while (radio.available()) {
      payloadSize = radio.getDynamicPayloadSize();
      if (payloadSize == sizeof(slavePkt2)) {
        radio.read(&slavePkt2, payloadSize);
        rxCount++;
      } else {
        radio.flush_rx();
      }
    }
  }
}

void nrf_logger(void) {
  static TickType_t lastTick = 0;
  const  TickType_t now      = xTaskGetTickCount();

  if (now - lastTick < pdMS_TO_TICKS(1000)) {
      return; // Update every second
  }
  lastTick = now;

  uint32_t currentTimeMs = xTaskGetTickCount() * portTICK_PERIOD_MS;
    
  rtosPrintln("===================================");
  rtosPrintln("          MASTER STATUS");
  rtosPrintln("===================================");
  rtosPrintf("Time: %lu", currentTimeMs);
  rtosPrintf("Tx / Rx: %d / %d pkts", txSuccessCount, rxCount);
  rtosPrintln("Last Sent:");
  rtosPrintf("  Pkt1 (Rstick): X=%d, Y=%d, R2=%d", 
             masterPkt1.Rstick_X, masterPkt1.Rstick_Y, masterPkt1.R2);
  rtosPrintf("  Buttons: 0x%04X", masterPkt1.Buttons);
  rtosPrintln("Last Received:");
  rtosPrintf("  Pkt (Battery/Time): Bat=%d%%, Time=%lu", 
             slavePkt2.CarBatteryPercentage, slavePkt2.WorkingTime);
  rtosPrintln("===================================");
  rtosPrintf("Failed TX: %d", txFailureCount);

  if (rxCount < 1) {
    rtosPrintln("Disconnected!");
  }

  // Reset counters for the next period.
  txSuccessCount = 0;
  txFailureCount = 0;
  rxCount = 0;
}

void vNRFSetup() {
  rtosPrintln("MASTER Init...");
  if (!radio.begin()){
    rtosPrintln("Radio error!");
    while (1) { vTaskDelay(pdMS_TO_TICKS(100)); }
  }
  radio.setPALevel(PA_LEVEL);
  radio.setDataRate(RF24_250KBPS);
  radio.enableDynamicPayloads();
  radio.setAutoAck(false);
  radio.openReadingPipe(1, masterAddress);
  radio.openWritingPipe(slaveAddress);
  radio.setChannel(RADIO_CHANNEL);
  radio.startListening();
}

// vTask1NRF24
void vNRFTask(void *pvParameters) {
  vNRFSetup();
  
  int hz_period = 1000 / RADIO_HZ;
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(hz_period);

  for (;;) {
    masterTransmit();
    masterReceive();
    vTaskDelayUntil(&xLastWakeTime, period);
    nrf_logger();
  }
}