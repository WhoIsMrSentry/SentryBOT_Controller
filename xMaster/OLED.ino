#include <rtosSerial.h>
#include <Wire.h>
#include <U8g2lib.h>

// OLED ekranı için custom kütüphaneler
#include "src/SharedVariables.h"
#include "src/OLED/MountainLogo.h"

// Donanım I2C kullanan SSD1306 128x64 ekran (reset pini kullanılmıyor)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);

void OledSetup() {

    bool increasing = false;
    int brightness = 255;

    // ESP32'de I2C hatlarını SDA=21, SCL=22 olarak başlatıyoruz.
    Wire.begin(21, 22);
    u8g2.begin();

    MountainLogo(u8g2);

    while (true) {
        if (!increasing) { // Decreasing brightness first
            brightness -= 5;
            if (brightness <= 1) {
                brightness = 1;
                increasing = true;
            }
        } else { // Now increase brightness
            brightness += 5;
            if (brightness >= 255) {
                brightness = 255;
            }
        }
        u8g2.setContrast(brightness);
        if (increasing && (brightness == 255)) {
            break;
        }
        vTaskDelay(10);
    }
    u8g2.setContrast(1);  // Set contrast to 1 for increased lifetime
}

void OledSignalStrength(void) {
    static TickType_t lastTick = 0;
    const  TickType_t now      = xTaskGetTickCount();

    if (now - lastTick < pdMS_TO_TICKS(1000)) {
        return; // Update every second
    }
    lastTick = now;

    int diff = txSuccessCount - rxCount;

    if      (diff > 80) oledScreen1Data.signalLevel = 0;
    else if (diff > 60) oledScreen1Data.signalLevel = 1;
    else if (diff > 40) oledScreen1Data.signalLevel = 2;
    else if (diff > 20) oledScreen1Data.signalLevel = 3;
    else                oledScreen1Data.signalLevel = 4;
}

    static InputState copyInputState() {
        InputState local;
        portENTER_CRITICAL(&inputMux);
        local = inputState;
        portEXIT_CRITICAL(&inputMux);
        return local;
    }

    static MenuState copyMenuState() {
        MenuState local;
        portENTER_CRITICAL(&menuMux);
        local = menuState;
        portEXIT_CRITICAL(&menuMux);
        return local;
    }

    static void drawHeader(U8G2 &u8g2, const char *title) {
        u8g2.setFont(u8g2_font_5x8_tr);
        u8g2.drawStr(0, 8, title);
        u8g2.drawLine(0, 10, 127, 10);
    }

    static void drawStatus(U8G2 &u8g2, const InputState &input) {
        u8g2.clearBuffer();
        drawHeader(u8g2, "Status");
        u8g2.setFont(u8g2_font_5x8_tr);

        u8g2.drawStr(0, 22, "BLE:");
        u8g2.drawStr(30, 22, oledScreen1Data.bleConnected ? "ON" : "OFF");

        u8g2.drawStr(60, 22, "SIG:");
        u8g2.drawStr(90, 22, String(oledScreen1Data.signalLevel).c_str());

        u8g2.drawStr(0, 34, "Trig:");
        u8g2.drawStr(30, 34, input.trigger ? "ON" : "OFF");

        u8g2.drawStr(60, 34, "M1:");
        u8g2.drawStr(80, 34, input.motorSw1 ? "ON" : "OFF");

        u8g2.drawStr(100, 34, "M2:");
        u8g2.drawStr(118, 34, input.motorSw2 ? "ON" : "OFF");

        u8g2.drawStr(0, 48, "5D:");
        u8g2.drawStr(22, 48, input.dpadUp ? "U" : "-");
        u8g2.drawStr(34, 48, input.dpadDown ? "D" : "-");
        u8g2.drawStr(46, 48, input.dpadLeft ? "L" : "-");
        u8g2.drawStr(58, 48, input.dpadRight ? "R" : "-");
        u8g2.drawStr(70, 48, input.dpadCenter ? "C" : "-");

        u8g2.drawStr(0, 62, "Side:");
        u8g2.drawStr(30, 62, input.sideBtn1 ? "1" : "0");
        u8g2.drawStr(40, 62, input.sideBtn2 ? "1" : "0");

        u8g2.sendBuffer();
    }

    static void drawMenu(U8G2 &u8g2, const MenuState &menu) {
        const char *items[] = {"Settings", "Inputs", "Motor"};
        u8g2.clearBuffer();
        drawHeader(u8g2, "Menu");
        u8g2.setFont(u8g2_font_5x8_tr);

        for (uint8_t i = 0; i < 3; ++i) {
            uint8_t y = 22 + i * 12;
            if (menu.selection == i) {
                u8g2.drawStr(0, y, "> ");
            }
            u8g2.drawStr(12, y, items[i]);
        }
        u8g2.sendBuffer();
    }

    static void drawSettings(U8G2 &u8g2) {
        u8g2.clearBuffer();
        drawHeader(u8g2, "Settings");
        u8g2.setFont(u8g2_font_5x8_tr);

        u8g2.drawStr(0, 24, "Alert:");
        u8g2.drawStr(60, 24, oledScreen1Data.show_alert ? "ON" : "OFF");

        u8g2.drawStr(0, 62, "Left/Right: change");
        u8g2.sendBuffer();
    }

    static void drawInputs(U8G2 &u8g2, const InputState &input) {
        u8g2.clearBuffer();
        drawHeader(u8g2, "Inputs");
        u8g2.setFont(u8g2_font_5x8_tr);

        u8g2.drawStr(0, 22, "Joy:");
        u8g2.drawStr(30, 22, String(input.joyX).c_str());
        u8g2.drawStr(70, 22, String(input.joyY).c_str());

        u8g2.drawStr(0, 34, "JoySW:");
        u8g2.drawStr(50, 34, input.joyPressed ? "ON" : "OFF");

        u8g2.drawStr(70, 34, "S1/S2:");
        u8g2.drawStr(104, 34, input.sideBtn1 ? "1" : "0");
        u8g2.drawStr(114, 34, input.sideBtn2 ? "1" : "0");

        u8g2.drawStr(0, 46, "5D UDLR C:");
        u8g2.drawStr(70, 46, String(input.dpadUp ? "1" : "0").c_str());
        u8g2.drawStr(78, 46, String(input.dpadDown ? "1" : "0").c_str());
        u8g2.drawStr(86, 46, String(input.dpadLeft ? "1" : "0").c_str());
        u8g2.drawStr(94, 46, String(input.dpadRight ? "1" : "0").c_str());
        u8g2.drawStr(102, 46, String(input.dpadCenter ? "1" : "0").c_str());

        u8g2.drawStr(0, 58, "Trig/M1/M2:");
        u8g2.drawStr(70, 58, input.trigger ? "1" : "0");
        u8g2.drawStr(86, 58, input.motorSw1 ? "1" : "0");
        u8g2.drawStr(102, 58, input.motorSw2 ? "1" : "0");

        u8g2.sendBuffer();
    }

    static void drawMotor(U8G2 &u8g2, const MenuState &menu, const InputState &input) {
        u8g2.clearBuffer();
        drawHeader(u8g2, "Motor");
        u8g2.setFont(u8g2_font_5x8_tr);

        u8g2.drawStr(0, 24, "Armed:");
        u8g2.drawStr(50, 24, menu.motorArmed ? "ON" : "OFF");

        u8g2.drawStr(0, 36, "Switch1:");
        u8g2.drawStr(60, 36, input.motorSw1 ? "ON" : "OFF");

        u8g2.drawStr(0, 48, "Switch2:");
        u8g2.drawStr(60, 48, input.motorSw2 ? "ON" : "OFF");

        u8g2.drawStr(0, 62, "OK: toggle arm");
        u8g2.sendBuffer();
    }

// vTask2Oled
void vOledTask(void *pvParameters) {

    OledSetup();

    for (;;) {
            MenuState menu = copyMenuState();
            InputState input = copyInputState();

            if (menu.page == MENU_STATUS) {
                drawStatus(u8g2, input);
            } else if (menu.page == MENU_MAIN) {
                drawMenu(u8g2, menu);
            } else if (menu.page == MENU_SETTINGS) {
                drawSettings(u8g2);
            } else if (menu.page == MENU_INPUTS) {
                drawInputs(u8g2, input);
            } else if (menu.page == MENU_MOTOR) {
                drawMotor(u8g2, menu, input);
            }
        vTaskDelay(10);
        OledSignalStrength();
    }
}