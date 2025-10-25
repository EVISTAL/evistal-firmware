#include "task.h"
#include "diffuser.h"
#include "rgb.h"
#include "button.h"
#include "ble.h"
#include "log.h"

// Task handles
TaskHandle_t diffuserTaskHandle = NULL;
TaskHandle_t rgbTaskHandle = NULL;
TaskHandle_t buttonTaskHandle = NULL;
TaskHandle_t bleTaskHandle = NULL;

// Task functions
void diffuserTask(void *parameter) {
    logInfo("Diffuser task started");
    
    while (true) {
        updateDiffuser();
        vTaskDelay(pdMS_TO_TICKS(50)); // 50ms delay
    }
}

void rgbTask(void *parameter) {
    logInfo("RGB task started");
    
    while (true) {
        updateRGB();
        vTaskDelay(pdMS_TO_TICKS(100)); // 100ms delay
    }
}

void buttonTask(void *parameter) {
    logInfo("Button task started");
    
    while (true) {
        updateButton();
        vTaskDelay(pdMS_TO_TICKS(10)); // 10ms delay for responsive button
    }
}

void bleTask(void *parameter) {
    logInfo("BLE task started");
    
    while (true) {
        updateBLE();
        vTaskDelay(pdMS_TO_TICKS(100)); // 100ms delay
    }
}

void setupTasks() {
    logInfo("Setting up tasks...");
    
    // Create diffuser task (high priority for PWM timing)
    xTaskCreate(
        diffuserTask,
        "DiffuserTask",
        TASK_STACK_SIZE_MEDIUM,
        NULL,
        TASK_PRIORITY_HIGH,
        &diffuserTaskHandle
    );
    
    // Create RGB task (normal priority)
    xTaskCreate(
        rgbTask,
        "RgbTask",
        TASK_STACK_SIZE_MEDIUM,
        NULL,
        TASK_PRIORITY_NORMAL,
        &rgbTaskHandle
    );
    
    // Create button task (high priority for responsiveness)
    xTaskCreate(
        buttonTask,
        "ButtonTask",
        TASK_STACK_SIZE_SMALL,
        NULL,
        TASK_PRIORITY_HIGH,
        &buttonTaskHandle
    );
    
    // Create BLE task (normal priority)
    xTaskCreate(
        bleTask,
        "BleTask",
        TASK_STACK_SIZE_LARGE,
        NULL,
        TASK_PRIORITY_NORMAL,
        &bleTaskHandle
    );
    
    logInfo("All tasks created successfully");
}

void startTasks() {
    logInfo("Starting tasks...");
    
    if (diffuserTaskHandle != NULL) {
        vTaskResume(diffuserTaskHandle);
    }
    if (rgbTaskHandle != NULL) {
        vTaskResume(rgbTaskHandle);
    }
    if (buttonTaskHandle != NULL) {
        vTaskResume(buttonTaskHandle);
    }
    if (bleTaskHandle != NULL) {
        vTaskResume(bleTaskHandle);
    }
    
    logInfo("All tasks started");
}

void stopTasks() {
    logInfo("Stopping tasks...");
    
    if (diffuserTaskHandle != NULL) {
        vTaskSuspend(diffuserTaskHandle);
    }
    if (rgbTaskHandle != NULL) {
        vTaskSuspend(rgbTaskHandle);
    }
    if (buttonTaskHandle != NULL) {
        vTaskSuspend(buttonTaskHandle);
    }
    if (bleTaskHandle != NULL) {
        vTaskSuspend(bleTaskHandle);
    }
    
    logInfo("All tasks stopped");
}
