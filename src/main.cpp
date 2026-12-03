#include <Arduino.h>
#include "MachineController.h"
#include "config.h"

#include <Arduino.h>
#include "MachineController.h"
#include "config.h"

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);

    initializeMachine();
}

void loop()
{
    updateMachine();
}

