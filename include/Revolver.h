
#pragma once
#include <Arduino.h>

namespace FilterSystem {

    constexpr uint8_t MAX_FILTERS = 8;

    void begin();

    void turnCW();
    void turnCCW();

    uint8_t getFiltersRemaining();

    void beginRefill();
    bool isRefilling();
    bool refillFilters();

    void filterDispensed();
}