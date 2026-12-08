#include <Arduino.h>
#include "MachineController.h"
#include "config.h"

//Code and additional information available at https://github.com/tavonunderwood/one-touch-coffee-machine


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

