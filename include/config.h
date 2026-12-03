#pragma once
#include <Arduino.h>

// ===== Serial diagnostics =====
constexpr unsigned long SERIAL_BAUD_RATE = 115200UL;

// ===== Rotary encoder with integral push button =====
// Set true if the knob's direction is reversed in your installation.
constexpr bool ENCODER_REVERSE_DIRECTION = true;
// Many mechanical encoders generate 4 valid transitions per click.
// If yours takes two clicks to change a setting, try 2.
constexpr uint8_t ENCODER_TRANSITIONS_PER_DETENT = 4;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 40UL;

// ===== Grinder =====
// Current prototype runs the Pololu 50:1 gearmotor at fixed PWM.
// Dose is estimated from elapsed time; there is no speed feedback.
constexpr uint8_t GRINDER_PWM_VALUE = 250;  // TODO: Chaange this
constexpr bool GRINDER_DIRECTION_HIGH = false;
constexpr unsigned long MIN_GRIND_TIME_MS = 5000UL;
constexpr unsigned long MAX_GRIND_TIME_MS = 90000UL;
constexpr unsigned long DEFAULT_GRIND_TIME_MS = 30000UL; //30 seconds for ~ 6.13 grams
constexpr unsigned long GRIND_TIME_STEP_MS = 5000UL;
constexpr unsigned long GRINDER_HARD_TIMEOUT_MS = 95000UL;

// Optional estimate from an earlier calibration; NOT closed-loop dosing.
constexpr float APPROX_GRINDER_RPM = 200.0f;
constexpr float APPROX_GRAMS_PER_100_REVS = 6.13f;
constexpr float GRAMS_PER_MINUTE = APPROX_GRAMS_PER_100_REVS * APPROX_GRINDER_RPM / 100.0f;

// ===== Demonstration brewing =====
// No heater/water/pump used: this is just a timed pause.
constexpr unsigned long BREW_SIMULATION_TIME_MS = 120000UL;

// ===== Filter disposal servo =====
// These are servo commands, not guaranteed actual shaft displacement.
// Set HOME and DUMP to suit the physical linkage without binding.
constexpr uint8_t FILTER_HOME_ANGLE_DEG = 55;
constexpr uint8_t FILTER_DUMP_ANGLE_DEG = 25;
constexpr unsigned long FILTER_DUMP_HOLD_MS = 3000UL;
constexpr unsigned long FILTER_RETURN_SETTLE_MS = 1500UL;

// ===== Revolver Control =====

// 200 full steps/revolution
// 8 positions, separated by 45 degrees
constexpr uint8_t REVOLVER_POSITIONS = 8;
constexpr uint16_t STEPPER_STEPS_PER_REV = 200;
constexpr uint16_t STEPS_PER_POSITION =
    STEPPER_STEPS_PER_REV / REVOLVER_POSITIONS;

// Time between step pulses
constexpr unsigned long CCW_TIME_MS = 40UL;
constexpr unsigned long CW_TIME_MS = 40UL;