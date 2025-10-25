#pragma once

#include <Arduino.h>
#include "conf.h"

void setupRGB();
void updateRGB();

// RGB control functions
void setRGBColor(int red, int green, int blue);
void turnRGBOff();

// Device RGB functions (only when RMOD=0)
void setDeviceRGB(int mode);
void updateDeviceRGB();
