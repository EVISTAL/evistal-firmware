#include "diffuser.h"
#include "nvs.h"

static bool s_diffuserOn = false;
static unsigned long s_lastToggleMs = 0;
static unsigned long s_intervalStartMs = 0;

void setupDiffuser() {
    pinMode(DIFFUSER_PIN, OUTPUT);
    ledcAttach(DIFFUSER_PIN, PWM_FREQ, PWM_RESOLUTION);
    ledcWrite(DIFFUSER_PIN, 0);
    s_diffuserOn = false;
    s_lastToggleMs = millis();
    s_intervalStartMs = millis();
}

void turnDiffuserOn() {
    ledcWrite(DIFFUSER_PIN, PWM_DUTY_CYCLE);
    s_diffuserOn = true;
}

void turnDiffuserOff() {
    ledcWrite(DIFFUSER_PIN, 0);
    s_diffuserOn = false;
}

void updateDiffuser() {
    int dmod = getDMOD();
    unsigned long now = millis();
    
    switch (dmod) {
        case DMOD_OFF:
            if (s_diffuserOn) {
                turnDiffuserOff();
            }
            break;
            
        case DMOD_CONTINUOUS:
            if (!s_diffuserOn) {
                turnDiffuserOn();
            }
            break;
            
        case DMOD_INTERVAL:
            // 2 seconds on, 1 second off
            unsigned long cycleTime = now - s_intervalStartMs;
            unsigned long cycleDuration = DIFFUSER_ON_TIME_MS + DIFFUSER_OFF_TIME_MS;
            
            if (cycleTime >= cycleDuration) {
                s_intervalStartMs = now;
                cycleTime = 0;
            }
            
            if (cycleTime < DIFFUSER_ON_TIME_MS) {
                if (!s_diffuserOn) {
                    turnDiffuserOn();
                }
            } else {
                if (s_diffuserOn) {
                    turnDiffuserOff();
                }
            }
            break;
    }
}
