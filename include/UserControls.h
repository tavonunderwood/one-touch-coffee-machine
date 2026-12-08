
#pragma once
// ===== User Controls =====
//button, encoder, and other user input handling
namespace UserControls {

    void begin();
    void update(bool allowDurationChange);

    bool consumeButtonPress();
    bool consumeButtonLongPress();

    unsigned long selectedGrindTimeMs();

}