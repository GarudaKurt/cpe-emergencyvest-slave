#include "lcdDisplay.h"
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

LCDDISPLAY::LCDDISPLAY(){};

void LCDDISPLAY::initLCD() {
  lcd.init();
  lcd.setBacklight(1);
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