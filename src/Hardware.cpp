#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "Hardware/Hardware.h"

void Hardware::PinSetup() {
    // setting pin modes for the ADC's SPI pins
    pinMode(MISO_PIN, INPUT);
    pinMode(CS2_PIN, OUTPUT);
    pinMode(CLK2_PIN, OUTPUT);

    pinMode(MENU_PIN, INPUT_PULLUP);
    pinMode(MENU_SCROLL_PIN, INPUT);

    pinMode(TEST_PIN, OUTPUT);
    digitalWrite(TEST_PIN, LOW);

    // initialising SPI's clock and CS pins
    digitalWrite(CS2_PIN, HIGH);
    digitalWrite(CLK2_PIN, LOW);
}