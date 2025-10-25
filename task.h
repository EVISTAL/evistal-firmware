#pragma once

#include <Arduino.h>
#include "conf.h"

// Task priorities
#define TASK_PRIORITY_HIGH    3
#define TASK_PRIORITY_NORMAL  2
#define TASK_PRIORITY_LOW     1

// Task stack sizes
#define TASK_STACK_SIZE_SMALL  2048
#define TASK_STACK_SIZE_MEDIUM 4096
#define TASK_STACK_SIZE_LARGE  8192

// Task handles
extern TaskHandle_t diffuserTaskHandle;
extern TaskHandle_t rgbTaskHandle;
extern TaskHandle_t buttonTaskHandle;
extern TaskHandle_t bleTaskHandle;

// Task functions
void diffuserTask(void *parameter);
void rgbTask(void *parameter);
void buttonTask(void *parameter);
void bleTask(void *parameter);

// Task management
void setupTasks();
void startTasks();
void stopTasks();
