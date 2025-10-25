#pragma once

// Application identifiers
#define APP_NAME "EVISTAL"
#define VERSION "v0.1.0"
#define DEVICE_ID "19675"

// Pin definitions
#define RGB_RED_PIN    32
#define RGB_GREEN_PIN  33
#define RGB_BLUE_PIN   27
#define BUTTON_PIN     26
#define DIFFUSER_PIN   18

// Diffuser modes
#define DMOD_OFF        0
#define DMOD_CONTINUOUS  1
#define DMOD_INTERVAL    2
#define DMOD_MAX         2

// RGB modes
#define RMOD_OFF         0
#define RMOD_CYCLE       1
#define RMOD_8COLORS     2
#define RMOD_WHITE       3
#define RMOD_MAX         3

// Device status
#define DEVICE_STATUS_SCANNING    "BLE_SCANNING"
#define DEVICE_STATUS_CONNECTED  "BLE_CONNECT"
#define DEVICE_STATUS_DISCONNECT "BLE_DISCONNECT"
#define DEVICE_STATUS_RESET      "FACTORY_RESET"

// Device RGB modes (only when RMOD=0)
#define DEVICE_RGB_SCANNING     1  // Blue fast blink
#define DEVICE_RGB_CONNECTED    2  // Blue 1 sec
#define DEVICE_RGB_DISCONNECT   3  // Red 1 sec
#define DEVICE_RGB_RESET        4  // Red fast blink 3 sec

// PWM configuration for diffuser
#define PWM_FREQ 108700
#define PWM_RESOLUTION 8
#define PWM_DUTY_CYCLE 127

// Timing constants
#define BUTTON_SHORT_PRESS_MS    500
#define BUTTON_LONG_PRESS_MS     2000
#define BUTTON_FACTORY_PRESS_MS  10000
#define DIFFUSER_ON_TIME_MS      2000
#define DIFFUSER_OFF_TIME_MS     1000
#define DEVICE_RGB_BLINK_MS      100
#define DEVICE_RGB_SOLID_MS      1000
#define DEVICE_RGB_RESET_MS      3000

// RGB color definitions for RMOD_8COLORS
#define RGB_COLOR_COUNT 8