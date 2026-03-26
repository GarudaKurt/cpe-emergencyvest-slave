#include "alertNotification.h"
#include <Adafruit_NeoPixel.h>
#include <Arduino.h>

#define LED_PIN   5
#define LED_COUNT 20

unsigned long BLINK_INTERVAL = 500;
unsigned long prevBlinkTime = 0;
bool blinkState = false; 

Adafruit_NeoPixel LEDstrip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

ALERTNOTIFICATION::ALERTNOTIFICATION(){};

void ALERTNOTIFICATION::initLEDStrips() {
  LEDstrip.begin();
  LEDstrip.clear();
  LEDstrip.show();
}

void ALERTNOTIFICATION::warnStrips() {
  if (millis() - prevBlinkTime >= BLINK_INTERVAL) {
    prevBlinkTime = millis();
    blinkState = !blinkState; 

    if (blinkState) {
      LEDstrip.fill(LEDstrip.Color(255, 0, 0));
    } else {
      LEDstrip.clear();
    }
    LEDstrip.show();
  }
}

void ALERTNOTIFICATION::stableStrips() {
  LEDstrip.clear();
  LEDstrip.show();
}