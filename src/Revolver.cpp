
#include <Arduino.h>
#include <EEPROM.h>
#include <Stepper.h>

#include "Revolver.h"
#include "pins.h"
#include "config.h"

namespace {

    // EEPROM addresses
    constexpr int COUNT_ADDR = 0;
    constexpr int INIT_ADDR = 1;
    constexpr int REFILL_ADDR = 2;

    constexpr uint8_t INIT_MARKER = 0xA5;
    constexpr uint8_t REFILL_MARKER = 0x5A;
    
    Stepper* myStepper = nullptr;
    uint8_t filtersRemaining = 0;
    bool refillInProgress = false;

    void moveStepper(uint16_t steps,
                     bool clockwise,
                     unsigned long stepIntervalMs)
    {
        digitalWrite(PIN_STEPPER_DIR,
                     clockwise ? HIGH : LOW);

        delayMicroseconds(10);

        for (uint16_t i = 0; i < steps; i++)
        {
            digitalWrite(PIN_STEPPER_STEP, HIGH);
            delayMicroseconds(10);

            digitalWrite(PIN_STEPPER_STEP, LOW);
            delay(stepIntervalMs);
        }
    }

} // Anonymous namespace

namespace FilterSystem {

    void begin()
    {
        pinMode(PIN_STEPPER_DIR, OUTPUT);
        pinMode(PIN_STEPPER_STEP, OUTPUT);
        pinMode(PIN_STEPPER_SLEEP, OUTPUT);

        digitalWrite(PIN_STEPPER_STEP, LOW);

        // Wake up the Pololu MP6500
        digitalWrite(PIN_STEPPER_SLEEP, HIGH);

        // Allow the driver to wake up
        delay(2);

        uint8_t saved = EEPROM.read(COUNT_ADDR);

        if (EEPROM.read(INIT_ADDR) != INIT_MARKER ||
            saved > MAX_FILTERS)
        {
            filtersRemaining = 0;
            EEPROM.update(COUNT_ADDR, 0);
            EEPROM.update(INIT_ADDR, INIT_MARKER);
        }
        else
        {
            filtersRemaining = saved;
        }

        // Restore refill state after power loss.
        refillInProgress =
            EEPROM.read(REFILL_ADDR) == REFILL_MARKER;

        Serial.print(F("[FILTER] Remaining: "));
        Serial.println(filtersRemaining);
    }

    void turnCW()
    {
        moveStepper(STEPS_PER_POSITION,
                    true, CW_TIME_MS);
    }

    void turnCCW()
    {
        moveStepper(STEPS_PER_POSITION,
                    false, CCW_TIME_MS);
    }

    uint8_t getFiltersRemaining()
    {
        return filtersRemaining;
    }

    bool isRefilling()
    {
        return refillInProgress;
    }

    void beginRefill()
    {
        if (filtersRemaining >= MAX_FILTERS)
            return;

        refillInProgress = true;

        EEPROM.update(REFILL_ADDR, REFILL_MARKER);

        Serial.print(F("[REFILL] Loaded: "));
        Serial.println(filtersRemaining);
    }

    // Called once for each confirmed filter insertion.
    // Returns true when all 8 filters are loaded.
    bool refillFilters()
    {
        if (!refillInProgress)
            return false;

        if (filtersRemaining >= MAX_FILTERS)
            return true;

        // Advance to the next loading position.
        turnCCW();

        // Count the confirmed filter.
        ++filtersRemaining;

        // Save progress after each insertion.
        EEPROM.update(COUNT_ADDR, filtersRemaining);

        Serial.print(F("[REFILL] Loaded: "));
        Serial.print(filtersRemaining);
        Serial.print(F("/"));
        Serial.println(MAX_FILTERS);

        if (filtersRemaining == MAX_FILTERS)
        {
            refillInProgress = false;
            EEPROM.update(REFILL_ADDR, 0);

            Serial.println(F("[REFILL] Complete."));
            return true;
        }

        return false;
    }

    void filterDispensed()
    {
        if (refillInProgress || filtersRemaining == 0)
            return;

        --filtersRemaining;
        EEPROM.update(COUNT_ADDR, filtersRemaining);

        Serial.print(F("[FILTER] Remaining: "));
        Serial.println(filtersRemaining);
    }

} // namespace FilterSystem