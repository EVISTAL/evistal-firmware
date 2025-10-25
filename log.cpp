#include "log.h"

void logInfo(const String &msg) {
    Serial.println("[INFO] " + msg);
}

void logError(const String &msg) {
    Serial.println("[ERROR] " + msg);
}
