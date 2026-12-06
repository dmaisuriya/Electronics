#pragma once 

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

class VoltageGraph {
public:
    int graphStartX = 100;
    int graphStartY = 10;

    int graphEndX = 300;
    int graphEndY = 210;

    int lengthX = graphEndX - graphStartX;
    int lengthY = graphEndY - graphStartY;

    double maxVoltage = 0;
    double minVoltage = 0;
    double totalVoltage = 0;
    double squareTotalVoltage = 0;

    int dataBufferPixel[200];
    int counterY = -1;
    int counterX = -1;
    uint16_t dataBufferVoltage[200];

    static constexpr double V_REF = 5.0;
    static constexpr double ADC_CONV = V_REF/4096;

    void InitGraph (
        int graphStartX,
        int graphStartY, 
        int graphEndX,
        int graphEndY,
        int lengthX,
        int lengthY,
        GFXcanvas1 &canvas
    );

    Adafruit_ILI9341 tft;
    VoltageGraph();

    void InitArray();
    void DrawGraph(GFXcanvas1 &canvas);
    void DisplayStats(const int& mappedValue, const uint16_t& valueADC, GFXcanvas1 &canvas);
};
