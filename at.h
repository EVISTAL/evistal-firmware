#pragma once

#include <Arduino.h>

enum AtBaseName {
    AT_UNKNOWN = 0,
    AT_ERROR,        // For messages not starting with AT+
    AT_DMOD,
    AT_RMOD,
    AT_BLE_CONNECT,
    AT_BLE_DISCONNECT,
    AT_FACTORY_RESET,
    AT_VERSION,
    AT_DEVICE_STATUS,
    AT_ID,
    AT_RESTART
};

struct AtCommand {
    AtBaseName base;
    bool isQuery;
    String value; // raw value after '=' if any
    
    static AtCommand parse(const String &raw);
    static String compile(AtBaseName base, const String &value, bool isQuery, bool ok);
};