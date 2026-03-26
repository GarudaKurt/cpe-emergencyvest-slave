// Links: https://github.com/jim3692/Arduino-LiquidCrystal-SoftI2C-library
#include "lcdDisplay.h"

#include <Arduino.h>
#include <SoftwareWire.h>
#include <LiquidCrystal_SoftI2C.h>

// Create Software I2C
SoftwareWire *wire = new SoftwareWire(A2, A3);

// LCD object (same as working example)
LiquidCrystal_I2C lcd(0x27, 16, 2, wire);

LCDDISPLAY::LCDDISPLAY() {}

void LCDDISPLAY::initLCD() {

  wire->begin();

  lcd.begin();
  lcd.backlight();

  lcd.setCursor(1, 0);
  lcd.print("Initialize..");
}

void LCDDISPLAY::showDisplay(float mq135, float mq7, float dust, float temp) {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("CO:");
  lcd.print(mq135, 1);

  lcd.setCursor(8, 0);
  lcd.print("AQ:");
  lcd.print(mq7, 1);

  lcd.setCursor(0, 1);
  lcd.print("DT:");
  lcd.print(dust, 1);

  lcd.setCursor(8, 1);
  lcd.print("T:");
  lcd.print(temp, 1);
}

void LCDDISPLAY::warnDisplay(const char *message) {

  lcd.clear();

  lcd.setCursor(2, 0);
  lcd.print("===ALERT===");

  lcd.setCursor(0, 1);
  lcd.print(message);
}