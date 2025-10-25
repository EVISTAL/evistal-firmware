#include "conf.h"
#include "nvs.h"
#include "diffuser.h"
#include "rgb.h"
#include "button.h"
#include "ble.h"
#include "task.h"
#include "log.h"

void setup() {
    Serial.begin(115200);
    Serial.println(APP_NAME " " VERSION " starting...");
    
    // Initialize all modules
    nvsSetup();
    setupDiffuser();
    setupRGB();
    setupButton();
    setupBLE();
    
    // Setup and start tasks
    setupTasks();
    startTasks();
    
    logInfo("System initialized with multitasking");
    logInfo("DMOD: " + String(getDMOD()));
    logInfo("RMOD: " + String(getRMOD()));
    logInfo("Status: " + getDeviceStatus());
}

void loop() {
    // Main loop is now minimal - tasks handle everything
    // Just keep the watchdog happy and handle any critical system tasks
    vTaskDelay(pdMS_TO_TICKS(1000)); // 1 second delay
}
