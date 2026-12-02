/*
#include <Arduino.h>
#include <U8g2lib.h>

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

void setup(void) {
  Serial.begin(115200);
  
  hardware.PinSetup(); // initialise the GPIO pins
  display.InitArray(); // initialise the array that will store the data points for graphing voltage

  // start up the display
  display.u8g2.begin();
  display.u8g2.setFont(u8g2_font_04b_03_tr);
}

void loop(void) {
  menuControls.MenuButton(); // checks if the button for opening the menu is pressed
  menuControls.MenuDisplay(display); // displays the menu if the button is pressed

  if (menuControls.voltagePage == 1) { 
    menuControls.VoltageMode(display, adc); // if voltage page is requested to show, it displays it
  }
  
  vScale.VScaleButton();
  vScale.VScaleSettings(menuControls, display);

  display.u8g2.sendBuffer(); // sends buffer to OLED and actually displays whatever is prompted

}
*/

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

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "Hardware/Hardware.h"

// Hardware SPI constructor:
// CS, DC, RESET
Adafruit_ILI9341 tft(
    Hardware::CS_PIN,
    Hardware::DC_PIN,
    Hardware::RES_PIN
);

void setup()
{
    Serial.begin(115200);

    Serial.println("Starting TFT test");

    // Configure ESP32 hardware SPI with your pins:
    // SCLK, MISO, MOSI, SS
    SPI.begin(
        Hardware::CLK_PIN,
        -1,
        Hardware::SDA_PIN,
        Hardware::CS_PIN
    );

    tft.begin();

    Serial.println("TFT initialized");

    tft.setRotation(1);

    tft.fillScreen(ILI9341_RED);
    delay(1000);

    tft.fillScreen(ILI9341_GREEN);
    delay(1000);

    tft.fillScreen(ILI9341_BLUE);
    delay(1000);

    tft.fillScreen(ILI9341_BLACK);

    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
    tft.setCursor(10, 10);
    tft.println("TFT WORKING!");

    tft.drawRect(10, 50, 100, 60, ILI9341_RED);
    tft.fillRect(130, 50, 80, 60, ILI9341_GREEN);
    tft.drawLine(10, 130, 230, 130, ILI9341_YELLOW);
    tft.drawCircle(160, 190, 30, ILI9341_CYAN);

    Serial.println("Graphics test complete");
}

void loop()
{
}