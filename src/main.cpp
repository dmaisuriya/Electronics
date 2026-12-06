#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "Display/VoltageGraph.h"
#include "Hardware/Hardware.h"
#include "ADC/ADC.h"
#include "Display/Menu.h"
#include "Display/VoltageScale.h"

// initialising all my custom classes that each represents a different task of the project
Hardware hardware;
Menu menuControls;
ADC adc;
VoltageScale vScale;
VoltageGraph display;
GFXcanvas1 canvas(320, 240);

void setup(void) {
  Serial.begin(115200);
  
  hardware.PinSetup(); // initialise the GPIO pins
  display.InitArray(); // initialise the array that will store the data points for graphing voltage

  // start up the display
  SPI.begin(
      Hardware::CLK_PIN,
      -1,
      Hardware::MOSI_PIN,
      Hardware::CS_PIN
    );

  display.tft.begin();
  display.tft.setRotation(1);
  canvas.fillScreen(ILI9341_BLACK);

  canvas.setTextColor(ILI9341_WHITE);
  canvas.setTextSize(1);
  canvas.setTextWrap(false);
}

bool pinSetting = LOW;
unsigned long t1 = 0;

void loop(void) {
  menuControls.MenuButton(); // checks if the button for opening the menu is pressed
  menuControls.MenuDisplay(display, canvas); // displays the menu if the button is pressed

  if (millis() - t1 >= 1000) {
    t1 = millis();
    pinSetting = !pinSetting;
    digitalWrite(Hardware::TEST_PIN, pinSetting);
  }

  if (menuControls.voltagePage == 1) { 
    menuControls.VoltageMode(display, adc, canvas); // if voltage page is requested to show, it displays it
  }
  
  //vScale.VScaleButton();
  //vScale.VScaleSettings(menuControls, canvas);

  display.tft.drawBitmap(0, 0, canvas.getBuffer(), canvas.width(), canvas.height(), ILI9341_WHITE, ILI9341_BLACK);
}


// BELOW is the rotary encoder test code

/*
#include <Arduino.h>

#define CLK 26
#define DT  25

int8_t encoderCount = 0;
uint8_t encoderPrev = 3;

int8_t lookupTable[] = {
  0, -1, 1, 0,
  1, 0, 0, -1, 
  -1, 0, 0, 1, 
  0, 1, -1, 0
};

void encoderISR() {
  uint8_t encoderCurr = (digitalRead(CLK) << 1) | digitalRead(DT);
  uint8_t lookUpIndex = (encoderPrev << 2) | encoderCurr;

  encoderCount = encoderCount + lookupTable[lookUpIndex];
  encoderPrev = encoderCurr;

  Serial.println(encoderCount);
}

void setup() {
  Serial.begin(115200);

  pinMode(CLK, INPUT);
  pinMode(DT, INPUT);

  attachInterrupt(digitalPinToInterrupt(CLK), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(DT), encoderISR, CHANGE);
}

void loop() {
  int16_t steps = 0;

  noInterrupts();

  if (encoderCount >= 4) {
    encoderCount -= 4;
    steps = 4;
  }
  else if (encoderCount <= -4) {
    encoderCount += 4;
    steps = -4;
  }

  interrupts();

  if (steps == 4) {
    Serial.println("CLOCKWISE");
  }
  else if (steps == -4) {
    Serial.println("ANTICLOCKWISE");
  }
  
}
*/
