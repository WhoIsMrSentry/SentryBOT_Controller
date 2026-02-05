// SLAVE.ino

// vTask1NRF24.ino
extern void vNRFTask(void *pvParameters);

// vTask3Logger.ino
extern void vLoggerTask(void *pvParameters);
TaskHandle_t loggerTaskHandle = NULL;
bool loggerTaskRunning = true;


void setup() {
  Serial.begin(115200);
  while(!Serial){ vTaskDelay(pdMS_TO_TICKS(10)); }
  xTaskCreatePinnedToCore(vNRFTask, "NRF Task", 4096, NULL, 3, NULL, 1);

  xTaskCreatePinnedToCore(vLoggerTask, "Logger Task", 4096, NULL, 1, &loggerTaskHandle, 1);
}

void loop() {
  String input;
  for (;;) {
    if (Serial.available()) {
      input = Serial.readStringUntil('\n');
      input.trim();
      if (input.equalsIgnoreCase("debug")) {
        loggerTaskRunning
          ? (vTaskSuspend(loggerTaskHandle), Serial.println(F("Logger task suspended.")))
          : (vTaskResume(loggerTaskHandle), Serial.println(F("Logger task resumed.")));
        loggerTaskRunning = !loggerTaskRunning;
      }
    }
    vTaskDelay(3000);
  }
}
