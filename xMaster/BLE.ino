#include <rtosSerial.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include "src/SharedVariables.h"

#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHAR_UUID    "beb5483e-36e1-4688-b7f5-ea07361b26a8"

BLECharacteristic *pCharacteristic;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* server) override {
    oledScreen1Data.bleConnected = true;
    deviceConnected = true;
    rtosPrintln("Client connected");
  }
  void onDisconnect(BLEServer* server) override {
    deviceConnected = false;
    oledScreen1Data.bleConnected = false;
    rtosPrintln("Client disconnected");
    server->startAdvertising();
    rtosPrintln("Advertising restarted");
  }
};

class MyCharCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *characteristic) override {
    String msg = characteristic->getValue();
    if (msg.length()) {
      rtosPrintf("Received: %s", msg.c_str());
    }
  }
};

void initBLE(String deviceName) {
  rtosPrintln("BLE device name: " + deviceName);

  BLEDevice::init(deviceName.c_str());
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new MyServerCallbacks());

  BLEService *service = server->createService(SERVICE_UUID);
  pCharacteristic = service->createCharacteristic(
                        CHAR_UUID,
                        BLECharacteristic::PROPERTY_READ   |
                        BLECharacteristic::PROPERTY_WRITE  |
                        BLECharacteristic::PROPERTY_NOTIFY
                      );
  pCharacteristic->setCallbacks(new MyCharCallbacks());
  pCharacteristic->setValue("Hello from ESP32");
  pCharacteristic->addDescriptor(new BLE2902());
  service->start();

  server->startAdvertising();
  rtosPrintln("Advertising started");
}

void setupBLE() {
  // Create a unique device name using the chip ID
  uint64_t chipid = ESP.getEfuseMac();
  char chipIdStr[17];
  sprintf(chipIdStr, "%016llX", chipid);
  String deviceName = "Mountain-Esp32-" + String(chipIdStr);
  rtosPrintln("BLE device name: " + deviceName);

  initBLE(deviceName);
}

void sendBLE(const char* msg) {
  pCharacteristic->setValue(msg);
  if (deviceConnected) {
    pCharacteristic->notify();
  }
  rtosPrintf("Sent: %s", msg);
}

// Remove the processSerial function - only main loop handles serial input
void vBleTask(void *pvParameters) {
  setupBLE();
  for (;;) {
    // Just handle BLE operations, no serial input
    vTaskDelay(3000);
  }
}