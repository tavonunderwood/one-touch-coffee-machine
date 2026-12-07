#include <Arduino.h>
#include "MachineController.h"
//uncomment this for full trial
#include "config.h"

// #include <Stepper.h>

// constexpr int STEPS_PER_REV = 200;
// constexpr int STEPS_PER_POSITION = 25;

// // Arduino Mega pins
// constexpr int AIN1 = 24;
// constexpr int AIN2 = 25;
// constexpr int BIN1 = 26;
// constexpr int BIN2 = 27;

// Stepper myStepper(
//     STEPS_PER_REV,
//     AIN1, AIN2, BIN1, BIN2
// );

// void setup()
// {
//     myStepper.setSpeed(15); // RPM
// }

// void loop()
// {
//     myStepper.step(-STEPS_PER_POSITION); // Forward 45°
//     delay(1000);
// }

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);
    //digitalWrite(8, HIGH);

    initializeMachine();
}

void loop()
{
    updateMachine();
}

