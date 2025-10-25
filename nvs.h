#pragma once

#include <Arduino.h>
#include "conf.h"

void nvsSetup();

// DMOD/RMOD persistence
int getDMOD();
void setDMOD(int mode);
int getRMOD();
void setRMOD(int mode);

// Device status
String getDeviceStatus();
void setDeviceStatus(const String &status);

// Factory reset function
void factoryReset();