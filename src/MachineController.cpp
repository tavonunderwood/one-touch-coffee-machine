
#include <Arduino.h>

#include "MachineController.h"
#include "Grinder.h"
#include "Revolver.h"
#include "UserControls.h"
#include "pins.h"
#include "config.h"

namespace {

    MachineState state = MachineState::IDLE;
    unsigned long stateStartMs = 0;
    unsigned long activeGrindTimeMs = DEFAULT_GRIND_TIME_MS;

    void changeState(MachineState next)
    {
        if (state == MachineState::GRINDING &&
            next != MachineState::GRINDING)
        {
            Grinder::stop();
        }

        state = next;

        switch (next)
        {
            case MachineState::IDLE:
                Grinder::stop();

                Serial.println(F(
                    "[IDLE] Turn knob to select grind time."
                ));
                Serial.println(F(
                    "Press to start. Hold 3 seconds to refill."
                ));
                break;

            case MachineState::GRINDING:
                Grinder::start();

                Serial.print(F("[GRINDING] Motor ON for "));
                Serial.print(activeGrindTimeMs / 1000UL);
                Serial.println(F(" s."));
                break;

            case MachineState::BREW_WAIT:
                Serial.print(F(
                    "[BREW WAIT] Simulating brewing for "
                ));
                Serial.print(
                    BREW_SIMULATION_TIME_MS / 1000UL
                );
                Serial.println(F(" s."));
                break;

            case MachineState::DISPOSING:
                FilterSystem::turnCCW();

                delay(FILTER_RETURN_SETTLE_MS);

                Serial.println(F(
                    "[DISPOSING] Simulated disposal interval started."
                ));
                break;

            case MachineState::RETURNING:
                Grinder::stop();

                Serial.println(F(
                    "[RETURNING] Simulated mechanism return."
                ));
                break;

            case MachineState::REFILLING:
                Grinder::stop();

                FilterSystem::beginRefill();

                Serial.println(F(
                    "[REFILLING] Insert a filter."
                ));
                Serial.println(F(
                    "Press knob to advance carousel."
                ));
                break;

            case MachineState::ERROR:
                Grinder::stop();

                Serial.println(F(
                    "[ERROR] Motor stopped. Press knob to acknowledge."
                ));
                break;
        }

        stateStartMs = millis();
    }
}

void initializeMachine()
{
    pinMode(PIN_STATUS_LED, OUTPUT);
    digitalWrite(PIN_STATUS_LED, LOW);

    Grinder::begin();
    FilterSystem::begin();
    UserControls::begin();

    Serial.println(F(
        "Coffee machine prototype initialized."
    ));

    Serial.println(F(
        "Press knob during a cycle to cancel."
    ));

    if (FilterSystem::isRefilling() ||
        FilterSystem::getFiltersRemaining() == 0)
    {
        changeState(MachineState::REFILLING);
    }
    else
    {
        changeState(MachineState::IDLE);
    }
}

void updateMachine()
{
    UserControls::update(state == MachineState::IDLE);

    // ===== THREE-SECOND LONG PRESS =====
    if (UserControls::consumeButtonLongPress())
    {
        if (state == MachineState::IDLE)
        {
            if (FilterSystem::getFiltersRemaining() <
                FilterSystem::MAX_FILTERS)
            {
                Serial.println(F(
                    "[REFILL] Long press detected."
                ));

                changeState(MachineState::REFILLING);
            }
            else
            {
                Serial.println(F(
                    "[REFILL] Carousel already full."
                ));
            }
        }

        return;
    }

    // ===== NORMAL SHORT PRESS =====
    if (UserControls::consumeButtonPress())
    {
        if (state == MachineState::REFILLING)
        {
            if (FilterSystem::refillFilters())
            {
                changeState(MachineState::IDLE);
            }
        }
        else if (state == MachineState::IDLE)
        {
            if (FilterSystem::getFiltersRemaining() == 0)
            {
                changeState(MachineState::REFILLING);
            }
            else
            {
                activeGrindTimeMs =
                    UserControls::selectedGrindTimeMs();

                changeState(MachineState::GRINDING);
            }
        }
        else if (state == MachineState::ERROR)
        {
            changeState(MachineState::IDLE);
        }
        else
        {
            Serial.println(F(
                "[CANCEL] Cycle stopped."
            ));

            changeState(MachineState::RETURNING);
        }

        return;
    }

    const unsigned long elapsedMs =
        millis() - stateStartMs;

    // ===== AUTOMATIC STATE TRANSITIONS =====
    switch (state)
    {
        case MachineState::IDLE:
        case MachineState::REFILLING:
        case MachineState::ERROR:
            break;

        case MachineState::GRINDING:
            if (elapsedMs >= GRINDER_HARD_TIMEOUT_MS)
            {
                changeState(MachineState::ERROR);
            }
            else if (elapsedMs >= activeGrindTimeMs)
            {
                changeState(MachineState::BREW_WAIT);
            }
            break;

        case MachineState::BREW_WAIT:
            if (elapsedMs >= BREW_SIMULATION_TIME_MS)
            {
                changeState(MachineState::DISPOSING);
            }
            break;

        case MachineState::DISPOSING:
            if (elapsedMs >= FILTER_DUMP_HOLD_MS)
            {
                FilterSystem::filterDispensed();

                changeState(MachineState::RETURNING);
            }
            break;

        case MachineState::RETURNING:
            if (elapsedMs >= FILTER_RETURN_SETTLE_MS)
            {
                if (FilterSystem::getFiltersRemaining() == 0)
                {
                    changeState(MachineState::REFILLING);
                }
                else
                {
                    changeState(MachineState::IDLE);
                }
            }
            break;
    }
}

MachineState getMachineState()
{
    return state;
}