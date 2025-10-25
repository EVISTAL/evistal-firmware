#pragma once

#include <Arduino.h>
#include "conf.h"

void setupButton();
void updateButton();

// Button state
enum ButtonState {
    BUTTON_IDLE,
    BUTTON_PRESSED,
    BUTTON_SHORT_PRESS,
    BUTTON_LONG_PRESS,
    BUTTON_FACTORY_PRESS
};

ButtonState getButtonState();
