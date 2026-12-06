#include <Arduino.h>
#include "MachineController.h"
#include "config.h"

#include <Arduino.h>
#include "MachineController.h"
#include "config.h"

#include <Arduino.h>

// ===== Pin Assignments =====
constexpr uint8_t STEP_PIN = 6;
constexpr uint8_t DIR_PIN = 7;
constexpr uint8_t SLEEP_PIN = 8;

// ===== Motor Settings =====
constexpr uint16_t STEPS_PER_REV = 200;
constexpr uint16_t STEPS_PER_MOVE = 25; // 45 degrees

constexpr unsigned long STEP_DELAY_MS = 40;
constexpr unsigned long MOVE_INTERVAL_MS = 5000;

unsigned long lastMoveMs = 0;

// Rotate motor 45 degrees clockwise
void rotate45CW()
{
    digitalWrite(DIR_PIN, HIGH);

    delayMicroseconds(10);

    for (uint16_t i = 0; i < STEPS_PER_MOVE; i++)
    {
        digitalWrite(STEP_PIN, HIGH);
        delayMicroseconds(10);

        digitalWrite(STEP_PIN, LOW);
        delay(STEP_DELAY_MS);
    }

    Serial.println("Rotated 45 degrees CW");
}

void setup()
{
    Serial.begin(115200);

    pinMode(STEP_PIN, OUTPUT);
    pinMode(DIR_PIN, OUTPUT);
    pinMode(SLEEP_PIN, OUTPUT);

    digitalWrite(STEP_PIN, LOW);
    digitalWrite(DIR_PIN, HIGH);

    // Wake up MP6500 driver
    digitalWrite(SLEEP_PIN, HIGH);
    delay(2);

    lastMoveMs = millis();

    Serial.println("Stepper test initialized.");
}

void loop()
{
    unsigned long currentMs = millis();

    if (currentMs - lastMoveMs >= MOVE_INTERVAL_MS)
    {
        lastMoveMs = currentMs;
        rotate45CW();
    }
}

// void setup()
// {
//     Serial.begin(SERIAL_BAUD_RATE);
//     //digitalWrite(8, HIGH);

//     initializeMachine();
// }

// void loop()
// {
//     updateMachine();
// }

