#include "Hardware/Hardware.h"
#include "Display/Menu.h"
#include "Display/VoltageGraph.h"
#include "Display/VoltageScale.h"
#include "ADC/ADC.h"

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <Arduino.h>

void Menu::MenuButton() {
    int reading = digitalRead(Hardware::MENU_PIN);

    // Detect a change in button state
    if (reading != lastButtonStateMenu) {
        lastDebounceTime = millis();
    }

    // Check whether the state has remained stable for 10ms
    if ((millis() - lastDebounceTime) > debounceDelay) {

        if (reading != buttonStateMenu) {
            buttonStateMenu = reading;

            // Only trigger once when the button is pressed
            if (buttonStateMenu == LOW) {
                Serial.println("Button clicked!");
                triggeredButtonMenu = 1;
            }
        }
    }

    lastButtonStateMenu = reading;
}

void Menu::MenuDisplay(VoltageGraph &display, GFXcanvas1 &canvas) {
    int potVal = analogRead(Hardware::MENU_SCROLL_PIN);

    if (triggeredButtonMenu == 1) {
        // If we're on the voltage page, return to the menu
        if (voltagePage == 1) {
            voltagePage = 0;
            activeMenu = 1;
        }

        // If we're on starting blank screen, open the menu
        else if (activeMenu == 0) {
            activeMenu = 1;
        }

        // If we're on the menu, select voltage display
        else if (activeMenu == 1 && potVal <= 1000) {
            voltagePage = 1;
            activeMenu = 0;
        }

        // Consume the button press AFTER processing it
        
        triggeredButtonMenu = 0;
        scalePageOpen = 0;
    }

    // Draw the menu whenever it is active
    if (activeMenu == 1) {
        canvas.fillScreen(ILI9341_BLACK);

        canvas.setCursor(40, 5);
        canvas.print("MODE SELECT:");

        canvas.setCursor(30, 20);
        canvas.print("Voltage Display");

        canvas.setCursor(30, 30);
        canvas.print("Current Display");

        canvas.setCursor(30, 40);
        canvas.print("Capacitance Measure");

        canvas.setCursor(30, 50);
        canvas.print("Resistance Measure");

        if (potVal <= 1000) {
            canvas.drawCircle(selectPointX, selectPointY, selectPointR, ILI9341_WHITE);
        }
        else if (potVal > 1000 && potVal <= 2000) {
            canvas.drawCircle(selectPointX, selectPointY + 10, selectPointR, ILI9341_WHITE);
        }
        else if (potVal > 2000 && potVal <= 3000) {
            canvas.drawCircle(selectPointX, selectPointY + 20, selectPointR, ILI9341_WHITE);
        }
        else if (potVal > 3000) {
            canvas.drawCircle(selectPointX, selectPointY + 30, selectPointR, ILI9341_WHITE);
        }
    }
}

void Menu::VoltageMode(VoltageGraph &display, ADC &adc, GFXcanvas1 &canvas) {
    canvas.fillScreen(ILI9341_BLACK);

    adc.MapADCtoGraph(display.graphEndY, display.graphStartY);
  
    // call function to draw the graph axis
    display.InitGraph (
      display.graphStartX,
      display.graphStartY, 
      display.graphEndX, 
      display.graphEndY, 
      display.lengthX, 
      display.lengthY,
      canvas
    );

    display.DisplayStats(adc.mappedValue, adc.valueADC, canvas);
    display.DrawGraph(canvas);
}


