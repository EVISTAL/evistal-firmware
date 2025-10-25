#include "nvs.h"
#include <Preferences.h>
#include "rgb.h"

Preferences preferences;

static int s_dmod = DMOD_OFF;
static int s_rmod = RMOD_OFF;
static String s_deviceStatus = DEVICE_STATUS_SCANNING;

void nvsSetup() {
    preferences.begin("evistal", false);
    
    // Load saved values or use defaults
    s_dmod = preferences.getInt("dmod", DMOD_OFF);
    s_rmod = preferences.getInt("rmod", RMOD_OFF);
    s_deviceStatus = preferences.getString("status", DEVICE_STATUS_SCANNING);
    
    // Validate ranges
    if (s_dmod < DMOD_OFF || s_dmod > DMOD_MAX) {
        s_dmod = DMOD_OFF;
    }
    if (s_rmod < RMOD_OFF || s_rmod > RMOD_MAX) {
        s_rmod = RMOD_OFF;
    }
}

int getDMOD() {
    return s_dmod;
}

void setDMOD(int mode) {
    if (mode >= DMOD_OFF && mode <= DMOD_MAX) {
        s_dmod = mode;
        preferences.putInt("dmod", mode);
    }
}

int getRMOD() {
    return s_rmod;
}

void setRMOD(int mode) {
    if (mode >= RMOD_OFF && mode <= RMOD_MAX) {
        s_rmod = mode;
        preferences.putInt("rmod", mode);
    }
}

String getDeviceStatus() {
    return s_deviceStatus;
}

void setDeviceStatus(const String &status) {
    s_deviceStatus = status;
    preferences.putString("status", status);
}

void factoryReset() {
    preferences.clear();
    s_dmod = DMOD_OFF;
    s_rmod = RMOD_OFF;
    s_deviceStatus = DEVICE_STATUS_SCANNING;
}