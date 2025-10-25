#include "button.h"
#include "nvs.h"
#include "rgb.h"

static ButtonState s_buttonState = BUTTON_IDLE;
static unsigned long s_buttonPressStartMs = 0;
static bool s_buttonPressed = false;

void setupButton() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    s_buttonState = BUTTON_IDLE;
}

ButtonState getButtonState() {
    return s_buttonState;
}

void updateButton() {
    bool currentButtonState = !digitalRead(BUTTON_PIN); // Inverted due to pullup
    unsigned long now = millis();
    
    switch (s_buttonState) {
        case BUTTON_IDLE:
            if (currentButtonState && !s_buttonPressed) {
                s_buttonPressed = true;
                s_buttonPressStartMs = now;
                s_buttonState = BUTTON_PRESSED;
            }
            break;
            
        case BUTTON_PRESSED:
            if (!currentButtonState) {
                // Button released
                unsigned long pressDuration = now - s_buttonPressStartMs;
                
                if (pressDuration >= BUTTON_FACTORY_PRESS_MS) {
                    s_buttonState = BUTTON_FACTORY_PRESS;
                } else if (pressDuration >= BUTTON_LONG_PRESS_MS) {
                    s_buttonState = BUTTON_LONG_PRESS;
                } else if (pressDuration >= BUTTON_SHORT_PRESS_MS) {
                    s_buttonState = BUTTON_SHORT_PRESS;
                } else {
                    s_buttonState = BUTTON_IDLE;
                }
                s_buttonPressed = false;
            }
            break;
            
        case BUTTON_SHORT_PRESS:
            // Increment DMOD
            {
                int currentDMOD = getDMOD();
                int newDMOD = (currentDMOD + 1) % (DMOD_MAX + 1);
                setDMOD(newDMOD);
            }
            s_buttonState = BUTTON_IDLE;
            break;
            
        case BUTTON_LONG_PRESS:
            // Increment RMOD
            {
                int currentRMOD = getRMOD();
                int newRMOD = (currentRMOD + 1) % (RMOD_MAX + 1);
                setRMOD(newRMOD);
            }
            s_buttonState = BUTTON_IDLE;
            break;
            
        case BUTTON_FACTORY_PRESS:
            // Trigger factory reset
            setDeviceRGB(DEVICE_RGB_RESET);
            setDeviceStatus(DEVICE_STATUS_RESET);
            s_buttonState = BUTTON_IDLE;
            break;
    }
}
