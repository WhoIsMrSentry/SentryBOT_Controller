// Master.ino
#include <rtosSerial.h> // https://downloads.arduino.cc/libraries/logs/github.com/HamzaYslmn/Esp32-RTOS-Serial/
#include "src/SharedVariables.h"


// vTask1NRF24.ino
extern void vNRFTask(void *pvParameters);

// vTask2OLED.ino
extern void vOledTask(void *pvParameters);

// vTask3BLE.ino
extern void vBleTask(void *pvParameters);

// Input task
extern void vInputTask(void *pvParameters);

void setup() {
  Serial.begin(115200);
  while (!Serial) {delay(10);}

  // Initialize simple serial protection
  rtosSerialInit();

  xTaskCreatePinnedToCore(vNRFTask, "NRF Task", 4096, NULL, 3, NULL, 1);
  xTaskCreatePinnedToCore(vBleTask, "BLE Task", 4096, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(vOledTask, "OledTask", 4096, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(vInputTask, "InputTask", 4096, NULL, 2, NULL, 0);
}

void loop() {
  for (;;) {
    // Only main loop handles serial input to avoid conflicts
    String input = rtosRead();
    if (input.length() > 0) {
      if (input.equalsIgnoreCase("debug")) {
        loggerTaskRunning
          ? (vTaskSuspend(loggerTaskHandle), rtosPrintln("Logger task suspended."))
          : (vTaskResume(loggerTaskHandle), rtosPrintln("Logger task resumed."));
        loggerTaskRunning = !loggerTaskRunning;
      }
    }
    vTaskDelay(3000);
  }
}
