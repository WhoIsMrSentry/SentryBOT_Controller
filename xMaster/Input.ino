#include <Arduino.h>
#include "src/SharedVariables.h"

// ==============================
// PINOUT (ESP32S NodeMCU)
// ==============================
// OLED I2C: SDA=21, SCL=22 (set in OLED.ino)
// Joystick (analog): X=32, Y=33, SW=25
// 5D: Up=14, Down=27, Left=26, Right=16, Center=13, Side1=34, Side2=35
// Trigger: 4
// Motor switches: 36, 39
// Note: GPIO34-39 are input-only and require external pull-ups.

#define PIN_JOY_X       32
#define PIN_JOY_Y       33
#define PIN_JOY_SW      25

#define PIN_5D_UP       14
#define PIN_5D_DOWN     27
#define PIN_5D_LEFT     26
#define PIN_5D_RIGHT    16
#define PIN_5D_CENTER   13
#define PIN_5D_SIDE1    34
#define PIN_5D_SIDE2    35

#define PIN_TRIGGER     4
#define PIN_MOTOR_SW1   36
#define PIN_MOTOR_SW2   39

static const TickType_t kDebounceTicks = pdMS_TO_TICKS(30);

struct ButtonState {
  bool stable;
  bool lastRaw;
  TickType_t lastChange;
};

static bool readButton(uint8_t pin, bool activeLow) {
  bool raw = digitalRead(pin);
  return activeLow ? !raw : raw;
}

static bool updateButton(ButtonState &state, bool raw, TickType_t now) {
  if (raw != state.lastRaw) {
    state.lastRaw = raw;
    state.lastChange = now;
  }
  if ((now - state.lastChange) >= kDebounceTicks && state.stable != state.lastRaw) {
    state.stable = state.lastRaw;
    return true;
  }
  return false;
}

enum MenuAction : uint8_t {
  ACTION_NONE = 0,
  ACTION_UP,
  ACTION_DOWN,
  ACTION_LEFT,
  ACTION_RIGHT,
  ACTION_OK,
  ACTION_BACK,
  ACTION_MENU
};

static void applyMenuAction(MenuAction action) {
  if (action == ACTION_NONE) {
    return;
  }

  portENTER_CRITICAL(&menuMux);
  MenuState local = menuState;
  portEXIT_CRITICAL(&menuMux);

  if (action == ACTION_MENU) {
    local.page = (local.page == MENU_STATUS) ? MENU_MAIN : MENU_STATUS;
  } else if (local.page == MENU_STATUS) {
    if (action == ACTION_OK || action == ACTION_RIGHT) {
      local.page = MENU_MAIN;
    }
  } else if (local.page == MENU_MAIN) {
    const uint8_t maxItem = 2;
    if (action == ACTION_UP) {
      local.selection = (local.selection == 0) ? maxItem : (local.selection - 1);
    } else if (action == ACTION_DOWN) {
      local.selection = (local.selection >= maxItem) ? 0 : (local.selection + 1);
    } else if (action == ACTION_OK || action == ACTION_RIGHT) {
      if (local.selection == 0) local.page = MENU_SETTINGS;
      if (local.selection == 1) local.page = MENU_INPUTS;
      if (local.selection == 2) local.page = MENU_MOTOR;
    } else if (action == ACTION_BACK || action == ACTION_LEFT) {
      local.page = MENU_STATUS;
    }
  } else if (local.page == MENU_SETTINGS) {
    if (action == ACTION_RIGHT || action == ACTION_OK || action == ACTION_LEFT) {
      oledScreen1Data.show_alert = !oledScreen1Data.show_alert;
    } else if (action == ACTION_BACK) {
      local.page = MENU_MAIN;
    }
  } else if (local.page == MENU_INPUTS) {
    if (action == ACTION_BACK || action == ACTION_LEFT) {
      local.page = MENU_MAIN;
    }
  } else if (local.page == MENU_MOTOR) {
    if (action == ACTION_OK || action == ACTION_RIGHT) {
      local.motorArmed = !local.motorArmed;
    } else if (action == ACTION_BACK || action == ACTION_LEFT) {
      local.page = MENU_MAIN;
    }
  }

  portENTER_CRITICAL(&menuMux);
  menuState = local;
  portEXIT_CRITICAL(&menuMux);
}

static void setupInputPins() {
  pinMode(PIN_JOY_SW, INPUT_PULLUP);
  pinMode(PIN_5D_UP, INPUT_PULLUP);
  pinMode(PIN_5D_DOWN, INPUT_PULLUP);
  pinMode(PIN_5D_LEFT, INPUT_PULLUP);
  pinMode(PIN_5D_RIGHT, INPUT_PULLUP);
  pinMode(PIN_5D_CENTER, INPUT_PULLUP);

  pinMode(PIN_TRIGGER, INPUT_PULLUP);

  // Input-only pins, external pull-ups needed
  pinMode(PIN_5D_SIDE1, INPUT);
  pinMode(PIN_5D_SIDE2, INPUT);
  pinMode(PIN_MOTOR_SW1, INPUT);
  pinMode(PIN_MOTOR_SW2, INPUT);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void vInputTask(void *pvParameters) {
  setupInputPins();

  int16_t joyX = 2048;
  int16_t joyY = 2048;

  ButtonState bJoy = {false, false, 0};
  ButtonState bUp = {false, false, 0};
  ButtonState bDown = {false, false, 0};
  ButtonState bLeft = {false, false, 0};
  ButtonState bRight = {false, false, 0};
  ButtonState bCenter = {false, false, 0};
  ButtonState bSide1 = {false, false, 0};
  ButtonState bSide2 = {false, false, 0};
  ButtonState bTrigger = {false, false, 0};
  ButtonState bMotor1 = {false, false, 0};
  ButtonState bMotor2 = {false, false, 0};

  for (;;) {
    TickType_t now = xTaskGetTickCount();

    int rawX = analogRead(PIN_JOY_X);
    int rawY = analogRead(PIN_JOY_Y);
    joyX = (joyX * 3 + rawX) / 4;
    joyY = (joyY * 3 + rawY) / 4;

    bool changed = false;

    if (updateButton(bJoy, readButton(PIN_JOY_SW, true), now) && bJoy.stable) applyMenuAction(ACTION_OK);
    if (updateButton(bUp, readButton(PIN_5D_UP, true), now) && bUp.stable) applyMenuAction(ACTION_UP);
    if (updateButton(bDown, readButton(PIN_5D_DOWN, true), now) && bDown.stable) applyMenuAction(ACTION_DOWN);
    if (updateButton(bLeft, readButton(PIN_5D_LEFT, true), now) && bLeft.stable) applyMenuAction(ACTION_LEFT);
    if (updateButton(bRight, readButton(PIN_5D_RIGHT, true), now) && bRight.stable) applyMenuAction(ACTION_RIGHT);
    if (updateButton(bCenter, readButton(PIN_5D_CENTER, true), now) && bCenter.stable) applyMenuAction(ACTION_OK);
    if (updateButton(bSide1, readButton(PIN_5D_SIDE1, true), now) && bSide1.stable) applyMenuAction(ACTION_BACK);
    if (updateButton(bSide2, readButton(PIN_5D_SIDE2, true), now) && bSide2.stable) applyMenuAction(ACTION_MENU);

    changed |= updateButton(bTrigger, readButton(PIN_TRIGGER, true), now);
    changed |= updateButton(bMotor1, readButton(PIN_MOTOR_SW1, true), now);
    changed |= updateButton(bMotor2, readButton(PIN_MOTOR_SW2, true), now);

    portENTER_CRITICAL(&inputMux);
    inputState.joyX = joyX;
    inputState.joyY = joyY;
    inputState.joyPressed = bJoy.stable;
    inputState.dpadUp = bUp.stable;
    inputState.dpadDown = bDown.stable;
    inputState.dpadLeft = bLeft.stable;
    inputState.dpadRight = bRight.stable;
    inputState.dpadCenter = bCenter.stable;
    inputState.sideBtn1 = bSide1.stable;
    inputState.sideBtn2 = bSide2.stable;
    inputState.trigger = bTrigger.stable;
    inputState.motorSw1 = bMotor1.stable;
    inputState.motorSw2 = bMotor2.stable;
    portEXIT_CRITICAL(&inputMux);

    (void)changed;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
