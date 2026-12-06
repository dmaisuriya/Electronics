/*
#include "Display/VoltageScale.h"
#include "Hardware/Hardware.h"
#include "Display/Menu.h"

void VoltageScale::VScaleButton() {
  int reading = digitalRead(Hardware::VSCALE_PIN);

  // Detect a change in button state
  if (reading != lastButtonStateScale) {
    lastDebounceTimeV = millis();
  }

  // Check whether the state has remained stable for 10ms
  if ((millis() - lastDebounceTimeV) > debounceDelayV) {
    if (reading != buttonStateScale) {
      buttonStateScale = reading;

      // Only trigger once when the button is pressed
      if (buttonStateScale == LOW) {
        Serial.println("Button clicked!");
        triggeredButtonScale = 1;
      }
    }
  }
  lastButtonStateScale = reading;
}

void VoltageScale::VScaleSettings(Menu &menuControls, GFXcanvas1 &canvas) {
  if (triggeredButtonScale == 1 || menuControls.scalePageOpen == 1) {
    
    if (menuControls.triggeredButtonMenu == 1 && menuControls.voltagePage == 1) {
      triggeredButtonScale = 0;
    }
    else if (menuControls.activeMenu == 1) {
      triggeredButtonScale = 0;
    }
    else if (menuControls.activeMenu == 0 && menuControls.triggeredButtonMenu == 0 && menuControls.voltagePage == 0) {
      triggeredButtonScale = 0;
    }
    else {
      menuControls.scalePageOpen = 1;

      int potVal = analogRead(Hardware::MENU_SCROLL_PIN);

      canvas.fillScreen(ILI9341_BLACK);
      canvas.setCursor(35, 5);
      canvas.printf("VOLTAGE SCALER");

      canvas.setCursor(20, 20);
      canvas.printf("Centre Voltage: %.2fV", centreVoltage);

      canvas.setCursor(20, 30);
      canvas.printf("Voltage per div: %dV/div", vPerDiv);

      canvas.setCursor(20, 40);
      canvas.printf("No. of divs: %d", divQuantity);
      
      if (menuControls.scalePageOpen == 1 && triggeredButtonScale == 1) {
        scaleSelectOpt++;
        Serial.printf("%d\n", scaleSelectOpt);

        if (scaleSelectOpt > 2) {
          scaleSelectOpt = 0;
        }

        triggeredButtonScale = 0;
      }
      if (scaleSelectOpt == 0) {
        canvas.drawCircle(17, 25, 1, ILI9341_WHITE);
        centreVoltage = map(potVal, 0, 4095, 0, 500);
        centreVoltage /= 100;
      }
      else if (scaleSelectOpt == 1) {
        canvas.drawCircle(17, 40, 1, ILI9341_WHITE);
        vPerDiv = map(potVal, 0, 4095, 0, 10);
      }
      else if (scaleSelectOpt == 2) {
        canvas.drawCircle(17, 55, 1, ILI9341_WHITE);
        divQuantity = map(potVal, 0, 4095, 0, 5);
      }
    }
  }
}
*/