#include "at.h"

static AtBaseName parseBase(const String &name) {
    if (name == "DMOD") return AT_DMOD;
    if (name == "RMOD") return AT_RMOD;
    if (name == "BLE_CONNECT") return AT_BLE_CONNECT;
    if (name == "BLE_DISCONNECT") return AT_BLE_DISCONNECT;
    if (name == "FACTORY_RESET") return AT_FACTORY_RESET;
    if (name == "VERSION") return AT_VERSION;
    if (name == "DEVICE_STATUS") return AT_DEVICE_STATUS;
    if (name == "ID") return AT_ID;
    if (name == "RESTART") return AT_RESTART;
    return AT_UNKNOWN;
}

AtCommand AtCommand::parse(const String &raw) {
    AtCommand cmd{};
    cmd.base = AT_UNKNOWN;
    cmd.isQuery = false;
    cmd.value = "";
    
    String s = raw;
    s.trim();
    
    // Check if message starts with AT+
    if (!s.startsWith("AT+")) {
        cmd.base = AT_ERROR; // Message doesn't start with AT+
        return cmd;
    }
    
    s.remove(0, 3);
    
    int eq = s.indexOf('=');
    int q = s.indexOf('?');
    String name;
    
    if (q >= 0 && (eq < 0 || q < eq)) {
        name = s.substring(0, q);
        cmd.isQuery = true;
    } else if (eq >= 0) {
        name = s.substring(0, eq);
        cmd.value = s.substring(eq + 1);
        cmd.value.trim();
    } else {
        name = s;
    }
    name.trim();
    cmd.base = parseBase(name);
    return cmd;
}

String AtCommand::compile(AtBaseName base, const String &value, bool isQuery, bool ok) {
    String name;
    switch (base) {
        case AT_ERROR: name = "ERROR"; break;
        case AT_DMOD: name = "DMOD"; break;
        case AT_RMOD: name = "RMOD"; break;
        case AT_BLE_CONNECT: name = "BLE_CONNECT"; break;
        case AT_BLE_DISCONNECT: name = "BLE_DISCONNECT"; break;
        case AT_FACTORY_RESET: name = "FACTORY_RESET"; break;
        case AT_VERSION: name = "VERSION"; break;
        case AT_DEVICE_STATUS: name = "DEVICE_STATUS"; break;
        case AT_ID: name = "ID"; break;
        case AT_RESTART: name = "RESTART"; break;
        default: name = "UNKNOWN"; break;
    }
    
    String resp = "AT+" + name;
    if (isQuery) {
        resp += "=" + value;
    } else {
        resp += "#" + value + "=OK";
    }
    return resp;
}