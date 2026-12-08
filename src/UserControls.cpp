#include <Arduino.h>

#include "UserControls.h"
#include "pins.h"
#include "config.h"

namespace {

    // ===== BUTTON CONFIGURATION =====
    constexpr unsigned long BUTTON_HOLD_MS = 3000UL;
    constexpr unsigned long BUTTON_DEBOUNCE_MS = 40UL;

    bool lastRawPressed = false;
    bool stablePressed = false;
    bool longPressHandled = false;

    bool shortPressPending = false;
    bool longPressPending = false;

    unsigned long lastRawChangeMs = 0;
    unsigned long buttonPressStartMs = 0;

    // ===== ENCODER VARIABLES =====
    unsigned long selectedMs = DEFAULT_GRIND_TIME_MS;

    uint8_t previousAB = 0;
    int8_t quadratureSum = 0;

    uint8_t readAB()
    {
        return
            (static_cast<uint8_t>(
                digitalRead(PIN_ENCODER_A)) << 1)
            |
            static_cast<uint8_t>(
                digitalRead(PIN_ENCODER_B));
    }

    void printDuration()
    {
        Serial.print(F("Selected grind duration: "));
        Serial.print(selectedMs / 1000UL);
        Serial.println(F(" s (push knob to start)"));
    }

    void moveSelection(int8_t direction)
    {
        if (ENCODER_REVERSE_DIRECTION)
            direction = -direction;

        if (direction > 0 &&
            selectedMs <=
            MAX_GRIND_TIME_MS - GRIND_TIME_STEP_MS)
        {
            selectedMs += GRIND_TIME_STEP_MS;
            printDuration();
        }
        else if (direction < 0 &&
                 selectedMs >=
                 MIN_GRIND_TIME_MS + GRIND_TIME_STEP_MS)
        {
            selectedMs -= GRIND_TIME_STEP_MS;
            printDuration();
        }
    }

    // ===== BUTTON HANDLER =====
    void updateButton(bool allowLongPress)
    {
        const unsigned long now = millis();

        const bool rawPressed =
            digitalRead(PIN_ENCODER_BUTTON) == LOW;

        // Track changes in the raw input.
        if (rawPressed != lastRawPressed)
        {
            lastRawPressed = rawPressed;
            lastRawChangeMs = now;
        }

        // Process debounced button transitions.
        if ((now - lastRawChangeMs) >= BUTTON_DEBOUNCE_MS &&
            rawPressed != stablePressed)
        {
            stablePressed = rawPressed;

            if (stablePressed)
            {
                // Button was pressed.
                buttonPressStartMs = now;
                longPressHandled = false;
            }
            else
            {
                // Button was released.
                // Only issue a short press if no long
                // press occurred.
                if (!longPressHandled)
                {
                    shortPressPending = true;
                }
            }
        }

        // Detect three-second hold.
        if (stablePressed &&
            !longPressHandled &&
            (now - buttonPressStartMs) >= BUTTON_HOLD_MS)
        {
            longPressHandled = true;

            if (allowLongPress)
            {
                longPressPending = true;
            }
        }
    }

} // Anonymous namespace


namespace UserControls {

    void begin()
    {
        pinMode(PIN_ENCODER_A, INPUT_PULLUP);
        pinMode(PIN_ENCODER_B, INPUT_PULLUP);
        pinMode(PIN_ENCODER_BUTTON, INPUT_PULLUP);

        // Initialize encoder.
        previousAB = readAB();
        quadratureSum = 0;

        // Initialize button state.
        lastRawPressed =
            digitalRead(PIN_ENCODER_BUTTON) == LOW;

        stablePressed = lastRawPressed;

        lastRawChangeMs = millis();
        buttonPressStartMs = millis();

        longPressHandled = false;
        shortPressPending = false;
        longPressPending = false;

        printDuration();
    }

    void update(bool allowDurationChange)
    {
        // ===== ENCODER UPDATE =====
        static const int8_t transitionDelta[16] =
        {
             0, -1,  1,  0,
             1,  0,  0, -1,
            -1,  0,  0,  1,
             0,  1, -1,  0
        };

        const uint8_t ab = readAB();

        const uint8_t index =
            static_cast<uint8_t>(
                (previousAB << 2) | ab
            );

        previousAB = ab;

        quadratureSum += transitionDelta[index];

        if (quadratureSum >=
            ENCODER_TRANSITIONS_PER_DETENT)
        {
            quadratureSum = 0;

            if (allowDurationChange)
                moveSelection(1);
        }
        else if (quadratureSum <=
                 -static_cast<int8_t>(
                     ENCODER_TRANSITIONS_PER_DETENT))
        {
            quadratureSum = 0;

            if (allowDurationChange)
                moveSelection(-1);
        }

        // ===== BUTTON UPDATE =====
        // Long presses only allowed while IDLE.
        updateButton(allowDurationChange);
    }

    bool consumeButtonPress()
    {
        const bool result = shortPressPending;
        shortPressPending = false;

        return result;
    }

    bool consumeButtonLongPress()
    {
        const bool result = longPressPending;
        longPressPending = false;

        return result;
    }

    unsigned long selectedGrindTimeMs()
    {
        return selectedMs;
    }

} // namespace UserControls
