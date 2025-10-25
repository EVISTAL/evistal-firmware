#include "rgb.h"
#include "nvs.h"

// 8-color palette for RMOD_8COLORS
static const int s_colorPalette[RGB_COLOR_COUNT][3] = {
    {255, 0, 0},   // Red
    {255, 128, 0}, // Orange
    {255, 255, 0}, // Yellow
    {0, 255, 0},   // Green
    {0, 255, 255}, // Cyan
    {0, 0, 255},   // Blue
    {128, 0, 255}, // Purple
    {255, 0, 255}  // Magenta
};

static int s_currentColorIndex = 0;
static unsigned long s_lastColorChangeMs = 0;
static unsigned long s_colorChangeInterval = 1000; // 1 second per color

// Device RGB state
static int s_deviceRGBMode = 0;
static unsigned long s_deviceRGBStartMs = 0;
static bool s_deviceRGBState = false;

void setupRGB() {
    pinMode(RGB_RED_PIN, OUTPUT);
    pinMode(RGB_GREEN_PIN, OUTPUT);
    pinMode(RGB_BLUE_PIN, OUTPUT);
    
    turnRGBOff();
    s_lastColorChangeMs = millis();
    s_deviceRGBStartMs = millis();
}

void setRGBColor(int red, int green, int blue) {
    analogWrite(RGB_RED_PIN, red);
    analogWrite(RGB_GREEN_PIN, green);
    analogWrite(RGB_BLUE_PIN, blue);
}

void turnRGBOff() {
    setRGBColor(0, 0, 0);
}

void setDeviceRGB(int mode) {
    s_deviceRGBMode = mode;
    s_deviceRGBStartMs = millis();
    s_deviceRGBState = false;
}

void updateDeviceRGB() {
    int rmod = getRMOD();
    
    // Only update device RGB when RMOD=0
    if (rmod != RMOD_OFF) {
        return;
    }
    
    unsigned long now = millis();
    unsigned long elapsed = now - s_deviceRGBStartMs;
    
    switch (s_deviceRGBMode) {
        case DEVICE_RGB_SCANNING:
            // Blue fast blink
            if ((elapsed / DEVICE_RGB_BLINK_MS) % 2 == 0) {
                setRGBColor(0, 0, 255); // Blue
            } else {
                turnRGBOff();
            }
            break;
            
        case DEVICE_RGB_CONNECTED:
            // Blue 1 second
            if (elapsed < DEVICE_RGB_SOLID_MS) {
                setRGBColor(0, 0, 255); // Blue
            } else {
                turnRGBOff();
            }
            break;
            
        case DEVICE_RGB_DISCONNECT:
            // Red 1 second
            if (elapsed < DEVICE_RGB_SOLID_MS) {
                setRGBColor(255, 0, 0); // Red
            } else {
                turnRGBOff();
            }
            break;
            
        case DEVICE_RGB_RESET:
            // Red fast blink 3 seconds
            if (elapsed < DEVICE_RGB_RESET_MS) {
                if ((elapsed / DEVICE_RGB_BLINK_MS) % 2 == 0) {
                    setRGBColor(255, 0, 0); // Red
                } else {
                    turnRGBOff();
                }
            } else {
                turnRGBOff();
            }
            break;
            
        default:
            turnRGBOff();
            break;
    }
}

void updateRGB() {
    int rmod = getRMOD();
    
    // If RMOD=0, let device RGB handle it
    if (rmod == RMOD_OFF) {
        updateDeviceRGB();
        return;
    }
    
    unsigned long now = millis();
    
    switch (rmod) {
        case RMOD_CYCLE:
            // Cycle through Red -> Green -> Blue
            if (now - s_lastColorChangeMs >= s_colorChangeInterval) {
                switch (s_currentColorIndex % 3) {
                    case 0: setRGBColor(255, 0, 0); break; // Red
                    case 1: setRGBColor(0, 255, 0); break; // Green
                    case 2: setRGBColor(0, 0, 255); break; // Blue
                }
                s_currentColorIndex++;
                s_lastColorChangeMs = now;
            }
            break;
            
        case RMOD_8COLORS:
            // Cycle through 8 colors
            if (now - s_lastColorChangeMs >= s_colorChangeInterval) {
                const int* color = s_colorPalette[s_currentColorIndex % RGB_COLOR_COUNT];
                setRGBColor(color[0], color[1], color[2]);
                s_currentColorIndex++;
                s_lastColorChangeMs = now;
            }
            break;
            
        case RMOD_WHITE:
            // Solid white
            setRGBColor(255, 255, 255);
            break;
            
        default:
            turnRGBOff();
            break;
    }
}
