#include "ble.h"
#include "at.h"
#include "cmdctrl.h"
#include "nvs.h"
#include "rgb.h"

// Mock BLE implementation - replace with actual BLE library
static bool s_bleConnected = false;

void setupBLE() {
    // Initialize BLE here
    // For now, start in scanning mode
    setDeviceStatus(DEVICE_STATUS_SCANNING);
    setDeviceRGB(DEVICE_RGB_SCANNING);
}

void updateBLE() {
    // Handle BLE events here
    // Check for connections, disconnections, etc.
}

void onBLECommand(const String &command) {
    AtCommand cmd = AtCommand::parse(command);
    String response = operateCmd(cmd);
    
    // Send response back via BLE
    // Serial.println("BLE TX: " + response);
    
    // Handle side effects
    switch (cmd.base) {
        case AT_BLE_DISCONNECT:
            // Disconnect BLE and go to scanning mode
            s_bleConnected = false;
            delay(1000); // Wait for red light
            setDeviceStatus(DEVICE_STATUS_SCANNING);
            setDeviceRGB(DEVICE_RGB_SCANNING);
            break;
            
        case AT_FACTORY_RESET:
            // Clear NVS and restart
            delay(3000); // Wait for red blinking
            factoryReset();
            ESP.restart();
            break;
            
        case AT_RESTART:
            ESP.restart();
            break;
            
        default:
            break;
    }
}