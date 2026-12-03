#pragma once

enum class MachineState {
    IDLE,
    GRINDING,
    BREW_WAIT,
    DISPOSING,
    RETURNING,
    REFILLING,
    ERROR
};

void initializeMachine();
void updateMachine();
MachineState getMachineState();
