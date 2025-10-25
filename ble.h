#pragma once

#include <Arduino.h>

void setupBLE();
void updateBLE();
void onBLECommand(const String &command);
