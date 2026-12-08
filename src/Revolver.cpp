
#include <Arduino.h>
#include <EEPROM.h>
#include <Stepper.h>

#include "Revolver.h"
#include "pins.h"
#include "config.h"

//anonymous namespace for private variables and functions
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

    // void moveStepper(uint16_t steps,
    //                  bool clockwise,
    //                  unsigned long stepIntervalMs)
    // {
    //     digitalWrite(PIN_STEPPER_DIR,
    //                  clockwise ? HIGH : LOW);

    //     delayMicroseconds(10);

    //     for (uint16_t i = 0; i < steps; i++)
    //     {
    //         digitalWrite(PIN_STEPPER_STEP, HIGH);
    //         delayMicroseconds(10);

    //         digitalWrite(PIN_STEPPER_STEP, LOW);
    //         delay(stepIntervalMs);
    //     }
    // }

} // Anonymous namespace

// ===== Revolver Control =====
namespace FilterSystem {

    // Initializes the stepper motor and reads EEPROM for filter count.
    //EEPROM is non-volatile memory that retains data after power loss.
    void begin()
    {
        // Initialize the four-input stepper controller.
        // The static object is constructed only once.
        static Stepper motor(
            STEPPER_STEPS_PER_REV,
            PIN_STEPPER_AIN1,
            PIN_STEPPER_AIN2,
            PIN_STEPPER_BIN1,
            PIN_STEPPER_BIN2
        );

        myStepper = &motor;
        myStepper->setSpeed(STEPPER_RPM);

        // ===== EEPROM Initialization =====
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
    // Turns the stepper motor clockwise by one filter position.
    bool turnCW()
    {
        if (myStepper == nullptr)
            return false;

        myStepper->step(STEPS_PER_POSITION);

        return true;
    }
    // Turns the stepper motor counter-clockwise by one filter position.
    bool turnCCW()
    {
        if (myStepper == nullptr)
            return false;

        myStepper->step(-STEPS_PER_POSITION);

        return true;
    }
    // Returns the number of filters remaining in the carousel.
    uint8_t getFiltersRemaining()
    {
        return filtersRemaining;
    }
    // Returns true if the system is currently in the process of refilling filters.
    bool isRefilling()
    {
        return refillInProgress;
    }
    // Begins the refill process, allowing the user to add filters to the carousel.
    // If the carousel is already full, this function does nothing.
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
    // Called when a filter has been successfully dispensed.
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