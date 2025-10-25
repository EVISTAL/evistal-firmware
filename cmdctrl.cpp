#include "cmdctrl.h"
#include "conf.h"
#include "nvs.h"
#include "rgb.h"

String operateCmd(const AtCommand &cmd) {
    bool ok = true;
    String value = "";
    
    // Handle ERROR and UNKNOWN cases
    if (cmd.base == AT_ERROR) {
        return "AT+ERROR#=OK";
    }
    
    if (cmd.base == AT_UNKNOWN) {
        return "AT+UNKNOWN#=OK";
    }
    
    switch (cmd.base) {
        case AT_DMOD:
            if (cmd.isQuery) {
                value = String(getDMOD());
            } else if (!cmd.value.isEmpty()) {
                int mode = cmd.value.toInt();
                if (mode >= DMOD_OFF && mode <= DMOD_MAX) {
                    setDMOD(mode);
                    value = String(mode);
                } else {
                    ok = false;
                    value = "";
                }
            }
            break;
            
        case AT_RMOD:
            if (cmd.isQuery) {
                value = String(getRMOD());
            } else if (!cmd.value.isEmpty()) {
                int mode = cmd.value.toInt();
                if (mode >= RMOD_OFF && mode <= RMOD_MAX) {
                    setRMOD(mode);
                    value = String(mode);
                } else {
                    ok = false;
                    value = "";
                }
            }
            break;
            
        case AT_BLE_CONNECT:
            setDeviceStatus(DEVICE_STATUS_CONNECTED);
            setDeviceRGB(DEVICE_RGB_CONNECTED);
            value = "OK";
            break;
            
        case AT_BLE_DISCONNECT:
            setDeviceStatus(DEVICE_STATUS_DISCONNECT);
            setDeviceRGB(DEVICE_RGB_DISCONNECT);
            value = "OK";
            break;
            
        case AT_FACTORY_RESET:
            setDeviceStatus(DEVICE_STATUS_RESET);
            setDeviceRGB(DEVICE_RGB_RESET);
            value = "OK";
            break;
            
        case AT_VERSION:
            if (cmd.isQuery) {
                value = VERSION;
            }
            break;
            
        case AT_DEVICE_STATUS:
            if (cmd.isQuery) {
                value = getDeviceStatus();
            }
            break;
            
        case AT_ID:
            if (cmd.isQuery) {
                value = DEVICE_ID;
            }
            break;
            
        case AT_RESTART:
            value = "OK";
            break;
            
        default:
            ok = false;
            value = "";
            break;
    }
    
    return AtCommand::compile(cmd.base, value, cmd.isQuery, ok);
}