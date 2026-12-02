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

void VoltageScale::VScaleSettings(Menu &menuControls, VoltageGraph &display) {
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

      display.u8g2.clearBuffer();
      display.u8g2.setCursor(35, 5);
      display.u8g2.printf("VOLTAGE SCALER");

      display.u8g2.setCursor(20, 20);
      display.u8g2.printf("Centre Voltage: %.2fV", centreVoltage);

      display.u8g2.setCursor(20, 30);
      display.u8g2.printf("Voltage per div: %dV/div", vPerDiv);

      display.u8g2.setCursor(20, 40);
      display.u8g2.printf("No. of divs: %d", divQuantity);
      
      if (menuControls.scalePageOpen == 1 && triggeredButtonScale == 1) {
        scaleSelectOpt++;
        Serial.printf("%d\n", scaleSelectOpt);

        if (scaleSelectOpt > 2) {
          scaleSelectOpt = 0;
        }

        triggeredButtonScale = 0;
      }
      if (scaleSelectOpt == 0) {
        display.u8g2.drawCircle(17, 25, 1);
        centreVoltage = map(potVal, 0, 4095, 0, 500);
        centreVoltage /= 100;
      }
      else if (scaleSelectOpt == 1) {
        display.u8g2.drawCircle(17, 40, 1);
        vPerDiv = map(potVal, 0, 4095, 0, 10);
      }
      else if (scaleSelectOpt == 2) {
        display.u8g2.drawCircle(17, 55, 1);
        divQuantity = map(potVal, 0, 4095, 0, 5);
      }
    }
  }
}
*/