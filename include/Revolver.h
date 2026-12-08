
#pragma once
#include <Arduino.h>
// ===== Revolver Control =====

namespace FilterSystem {

    constexpr uint8_t MAX_FILTERS = 8;

    void begin();

    bool turnCW();
    bool turnCCW();

    uint8_t getFiltersRemaining();

    void beginRefill();
    bool isRefilling();
    bool refillFilters();

    void filterDispensed();
}