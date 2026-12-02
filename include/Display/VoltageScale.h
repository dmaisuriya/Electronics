/*
#pragma once

#include "Display/Menu.h"

class VoltageScale {
public:
    int buttonStateScale = HIGH;
    int lastButtonStateScale = HIGH;
    int triggeredButtonScale = 0;

    const unsigned long debounceDelayV = 10;
    unsigned long lastDebounceTimeV = 0;

    int divQuantity = 0;
    int vPerDiv = 0;
    double centreVoltage = 0;

    int scaleSelectOpt = -1;

    void VScaleButton();
    void VScaleSettings(Menu &menuControls, VoltageGraph &display);
};
*/