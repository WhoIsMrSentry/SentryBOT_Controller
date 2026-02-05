#include "Arduino.h"

// Declare external variables and packet structures from the radio task file.
extern volatile uint16_t txSuccessCount;
extern volatile uint16_t txFailureCount;
extern volatile uint16_t rxCount;
extern MasterPacket1 masterPkt1;
extern MasterPacket2 masterPkt2;
extern SlavePacket1 slavePkt1;
extern SlavePacket2 slavePkt2;

void SerialLog(void) {
  uint32_t currentTimeMs = xTaskGetTickCount() * portTICK_PERIOD_MS;
    
  Serial.println(F("==================================="));
  Serial.println(F("          SLAVE STATUS"));
  Serial.println(F("==================================="));
  Serial.print(F("Time: "));
  Serial.println(currentTimeMs);
  Serial.print(F("Tx / Rx: "));
  Serial.print(txSuccessCount);
  Serial.print(F(" / "));
  Serial.print(rxCount);
  Serial.println(F(" pkts"));
  Serial.println(F("Last Received from Master:"));
  Serial.print(F("  Pkt1 (Rstick): X="));
  Serial.print(masterPkt1.Rstick_X);
  Serial.print(F(", Y="));
  Serial.print(masterPkt1.Rstick_Y);
  Serial.print(F(", R2="));
  Serial.println(masterPkt1.R2);
  Serial.print(F("  Pkt2 (Gear/Time): Gear="));
  Serial.print(masterPkt2.Gear);
  Serial.print(F(", Time="));
  Serial.println(masterPkt2.WorkingTime);
  Serial.println(F("Last Sent:"));
  Serial.print(F("  Pkt1 (GPS): Lat="));
  Serial.print(slavePkt1.GPS_Lat, 4);
  Serial.print(F(", Lon="));
  Serial.println(slavePkt1.GPS_Lon, 4);
  Serial.print(F("  Pkt2 (Battery/Time): Bat="));
  Serial.print(slavePkt2.CarBatteryPercentage);
  Serial.print(F("%, Time="));
  Serial.println(slavePkt2.WorkingTime);
  Serial.println(F("===================================\n"));
  Serial.print(F("Failed TX: "));
  Serial.println(txFailureCount);

  if (rxCount < 1) {
    Serial.println(F("Disconnected!"));
  }
  
  // Reset counters for the next period.
  txSuccessCount = 0;
  txFailureCount = 0;
  rxCount = 0;
}

void vLoggerTask(void*) {
  for (;;) {
    SerialLog();
    vTaskDelay(1000);
  }
}