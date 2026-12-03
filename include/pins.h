#pragma once
#include <Arduino.h>

// ===== Rotary Encoder =====
constexpr uint8_t PIN_ENCODER_A = 22;
constexpr uint8_t PIN_ENCODER_B = 30;
constexpr uint8_t PIN_ENCODER_BUTTON = 2;

// ===== Grinder Motor =====
// Cytron MD30C motor driver
constexpr uint8_t PIN_GRINDER_PWM = 5;
constexpr uint8_t PIN_GRINDER_DIR = 4;

// ===== Filter Disposal Servo =====
// Uncomment when servo is implemented
// constexpr uint8_t PIN_FILTER_SERVO = 12;

// ===== Status LED =====
constexpr uint8_t PIN_STATUS_LED = LED_BUILTIN;

// ===== Stepper Motor =====
// Pololu MP6500 #2966
constexpr uint8_t PIN_STEPPER_STEP = 6;
constexpr uint8_t PIN_STEPPER_DIR = 7;
constexpr uint8_t PIN_STEPPER_SLEEP = 8;