#include <Wire.h>
#include "alertNotification.h"
#include "lcdDisplay.h"
#include <DHT22.h>
// slave device
#define pinDATA    2
#define measurePin A0
#define ledPower   7

DHT22 dht22(pinDATA);
ALERTNOTIFICATION alerts;
LCDDISPLAY display;

const int SLAVE_ADDR   = 0x08;
const int buzzerPin    = 3;
const int warnBtn      = 9;
const int emergencyBtn = 10;

int samplingTime = 280;
int deltaTime    = 40;
int sleepTime    = 9680;

unsigned long warnStartTime = 0;
unsigned long warnDuration  = 5000;
unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 2000;

float voMeasured  = 0;
float calcVoltage = 0;
float dustDensity = 0;
float temperature = 0;
float humidity    = 0;
float CO  = 0.00;
float AQ  = 0.00;
bool  warnState   = false;

// Shared buffer between ISR and main loop
volatile bool requestReady = false;
String responseBuffer = "";   // what we send back to master
String receivedBuffer = "";   // what master sent us
volatile bool dataReceived = false;

// ── I2C Receive ISR (master sends to us) ──
void onReceive(int numBytes) {
  receivedBuffer = "";
  while (Wire.available()) {
    char c = Wire.read();
    receivedBuffer += c;
  }
  dataReceived = true;
}

// ── I2C Request ISR (master asks for our data) ──
void onRequest() {
  // Pad to 32 bytes with null chars so master reads cleanly
  char buf[32];
  memset(buf, 0, 32);
  responseBuffer.toCharArray(buf, 32);
  Wire.write((uint8_t*)buf, 32);
}

void parseMasterData(String data) {
  int coIndex = data.indexOf("CO:");
  int aqIndex = data.indexOf(",AQ:");
  if (coIndex != -1 && aqIndex != -1) {
    // Check if ",ON" is appended
    int onIndex = data.indexOf(",ON");
    String aqStr = (onIndex != -1)
                   ? data.substring(aqIndex + 4, onIndex)
                   : data.substring(aqIndex + 4);
    CO = data.substring(coIndex + 3, aqIndex).toFloat();
    AQ = aqStr.toFloat();

    if (onIndex != -1) {
      warnState = true;
      warnStartTime = millis();
    }
  }
}

void readDustSensor() {
  digitalWrite(ledPower, LOW);
  delayMicroseconds(samplingTime);
  voMeasured = analogRead(measurePin);
  delayMicroseconds(deltaTime);
  digitalWrite(ledPower, HIGH);
  delayMicroseconds(sleepTime);
}

void setup() {
  Serial.begin(9600);
  Serial.println("Init LEDs...");
  alerts.initLEDStrips();

  Serial.println("Init LCD...");
  display.initLCD();

  Wire.begin(SLAVE_ADDR);       // Nano joins I2C as slave 0x08
  Wire.onReceive(onReceive);    // register receive handler
  Wire.onRequest(onRequest);    // register request handler

  pinMode(ledPower, OUTPUT);
  digitalWrite(ledPower, HIGH);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);
  pinMode(warnBtn, INPUT_PULLUP);
  pinMode(emergencyBtn, INPUT_PULLUP);

  Serial.println("Slave ready");
}

void loop() {
  // ── 1. Process received I2C data ──
  if (dataReceived) {
    dataReceived = false;
    Serial.print("From ESP32: ");
    Serial.println(receivedBuffer);
    parseMasterData(receivedBuffer);
  }

  // ── 2. Read sensors on interval, update response buffer ──
  unsigned long now = millis();
  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;

    readDustSensor();
    calcVoltage = voMeasured * (5.0 / 1024.0);
    dustDensity = (170.0 * calcVoltage) - 0.1;
    if (dustDensity < 0) dustDensity = 0;
    float dustData = constrain(dustDensity, 165.0, 300.0);
    float dustVal  = map(dustData, 165.0, 300.0, 0, 100);

    temperature = dht22.getTemperature();
    humidity    = dht22.getHumidity();

    if (dht22.getLastError() != dht22.OK) {
      display.warnDisplay("DHT Error!");
      responseBuffer = "ERR";
    } else {
      responseBuffer  = "D:" + String(dustDensity, 2);
      responseBuffer += ",T:" + String(temperature, 2);
      responseBuffer += ",H:" + String(humidity, 2);
    }
    int coData = constrain(CO, 880, 980);
    int coValue = map(coData, 880, 980, 0, 100);

    int aqData = constrain(AQ, 780, 880);
    int aqValue = map(aqData, 780, 880, 0, 100);
    if (temperature > 37 || coValue > 80 || aqValue > 80 || dustVal == 100) {
      warnState = true;
      warnStartTime = millis();
    }

    display.showDisplay(CO, AQ, dustDensity, temperature);

    Serial.println("Response ready: " + responseBuffer);
  }

  if (digitalRead(warnBtn) == LOW) {
    warnState = true;
    warnStartTime = millis();
  }
  if (digitalRead(emergencyBtn) == LOW) {
    warnState = true;
    warnStartTime = millis();
  }

  if (warnState) {
    if (millis() - warnStartTime < warnDuration) {
      alerts.warnStrips();
      digitalWrite(buzzerPin, HIGH);
    } else {
      warnState = false;
      alerts.stableStrips();
      digitalWrite(buzzerPin, LOW);
    }
  } else {
    alerts.stableStrips();
    digitalWrite(buzzerPin, LOW);
  }
}