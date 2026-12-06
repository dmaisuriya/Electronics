#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <cmath>

#include "Hardware/Hardware.h"
#include "Display/VoltageGraph.h"
#include "Display/Menu.h"
#include "ADC/ADC.h"


VoltageGraph::VoltageGraph()
  : tft (
    Hardware::CS_PIN,
    Hardware::DC_PIN,
    Hardware::RES_PIN
    )
{}

// function to initialise an empty graph on the display
void VoltageGraph::InitGraph(int graphStartX, int graphStartY, int graphEndX, int graphEndY, int lengthX, int lengthY, GFXcanvas1 &canvas) {
  counterY = -1;
  counterX = -1;

  // calculating step size for scale on each axis
  int incrementY = 5;
  int incrementX = 10;
  int stepY = lengthY/incrementY;
  int stepX = lengthX/incrementX;

  // drawing the x and y axis lines
  canvas.drawFastVLine(graphStartX,graphStartY,lengthY, ILI9341_WHITE);
  canvas.drawFastHLine(graphStartX+1,graphEndY,lengthX, ILI9341_WHITE);

  // drawing the incremented scale lines on the y axis
  for (int i = graphStartY; i <= graphEndY; i += stepY) {
    canvas.drawLine(graphStartX-1, i, graphStartX-3, i, ILI9341_WHITE);
    for (int j = graphStartX; j <= graphEndX; j++) {
      if (j % 2 == 0) {
        canvas.drawPixel(j, i, ILI9341_WHITE);
      }
    }
    counterY++;
  }

  // drawing the incremented scale lines on the x axis
  for (int i = graphStartX; i <= graphEndX; i += stepX) {
    canvas.drawLine(i, graphEndY+1, i, graphEndY+3, ILI9341_WHITE);
    for (int j = graphEndY; j >= graphStartY; j--) {
      if (j % 2 == 0) {
        canvas.drawPixel(i, j, ILI9341_WHITE);
      }
    }
    counterX++;
  }
}

void VoltageGraph::InitArray() {
  // initialise all values to be initially at the bottom of the graph
  for (int i = 0; i < 80; i++) {
    dataBufferPixel[i] = graphEndY;
    dataBufferVoltage[i] = 0;
  }
}

void VoltageGraph::DrawGraph(GFXcanvas1 &canvas) {
  // go through all 80 pixels on the x-axis and connect adjacent points together to display a proper line graph
  for (int i = 0; i < lengthX-1; i++) {
    canvas.drawLine(i + graphStartX, dataBufferPixel[i], i + graphStartX + 1, dataBufferPixel[i+1], ILI9341_WHITE);
  }
}

void VoltageGraph::DisplayStats(const int& mappedValue, const uint16_t& valueADC, GFXcanvas1 &canvas) {

  maxVoltage = dataBufferVoltage[0];
  minVoltage = dataBufferVoltage[0];
  totalVoltage = 0;
  squareTotalVoltage = 0;

  for (int i = lengthX - 1; i > 0; i--) {
    dataBufferPixel[i] = dataBufferPixel[i-1];
    dataBufferVoltage[i] = dataBufferVoltage[i-1];
  }

  // replace the first value of the array with the most current reading and now the graph scrolls from left-right
  dataBufferPixel[0] = mappedValue;
  dataBufferVoltage[0] = valueADC;

  // finding max and min values 
  for (int i = 1; i < 80; i++) {
    if (dataBufferVoltage[i] >= maxVoltage) {
      maxVoltage = dataBufferVoltage[i];
    }
    if (dataBufferVoltage[i] <= minVoltage) {
      minVoltage = dataBufferVoltage[i];
    }
    totalVoltage += dataBufferVoltage[i];
    squareTotalVoltage += dataBufferVoltage[i]*dataBufferVoltage[i];
  }

  canvas.setCursor(graphStartX, graphEndY + 15);
  canvas.printf("%.2fV/div Y-Axis", V_REF/counterY);

  canvas.setCursor(graphStartX - 70, graphStartY + 10);
  canvas.printf("MAX: %.2fV", maxVoltage*ADC_CONV);

  canvas.setCursor(graphStartX - 70, graphStartY + 20);
  canvas.printf("MIN: %.2fV", minVoltage*ADC_CONV);

  canvas.setCursor(graphStartX - 70, graphStartY + 30);
  canvas.printf("AVG: %.2fV", (totalVoltage/80)*ADC_CONV);

  canvas.setCursor(graphStartX - 70, graphStartY + 40);
  canvas.printf("RMS: %.2fV", sqrt(squareTotalVoltage/80)*ADC_CONV);

  canvas.setCursor(graphStartX - 70, graphStartY + 50);
  canvas.printf("VOLT: %.2fV", dataBufferVoltage[0]*ADC_CONV);
}
