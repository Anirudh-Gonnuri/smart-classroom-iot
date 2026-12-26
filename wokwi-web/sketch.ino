// Smart Classroom Energy Management System (ESP32)
// PIR + LDR + DHT22 control a light LED and a fan LED. Status is printed on Serial every second.
#include <Arduino.h>
#include <DHTesp.h>
#include "rules.h"

const int PIN_PIR = 27, PIN_LDR = 34, PIN_DHT = 15, PIN_LIGHT = 25, PIN_FAN = 26;

DHTesp dht;
Classroom room;
float tempC = NAN;

// Wokwi photoresistor module: 10 k series resistor, LDR 50 k at 10 lux, gamma 0.7
float readLux() {
  float v = constrain(analogRead(PIN_LDR), 1, 4094) / 4095.0f * 3.3f;
  float ldrOhms = 10000 * v / (3.3f - v);
  return powf(50e3f * powf(10, 0.7f) / ldrOhms, 1 / 0.7f);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_LIGHT, OUTPUT);
  pinMode(PIN_FAN, OUTPUT);
  dht.setup(PIN_DHT, DHTesp::DHT22);
  Serial.println("Smart Classroom ready");
}

void loop() {
  static uint32_t lastTemp = 0, lastPrint = 0;
  uint32_t now = millis();

  if (now - lastTemp >= 2000 || lastTemp == 0) { lastTemp = now; tempC = dht.getTemperature(); }  // DHT22 limit: 0.5 Hz
  bool motion = digitalRead(PIN_PIR);
  float lux = readLux();

  room.update(now, motion, lux, tempC);
  digitalWrite(PIN_LIGHT, room.light);
  digitalWrite(PIN_FAN, room.fan);

  if (now - lastPrint >= 1000) {
    lastPrint = now;
    Serial.printf("[STATUS] light=%.0f lux (%s) | motion=%s | occupied=%s idle=%us | temp=%.1f C | LIGHT %s | FAN %s\n",
                  lux, room.dark ? "DARK" : "BRIGHT", motion ? "YES" : "no", room.occupied ? "YES" : "no",
                  (unsigned)room.idleSeconds(now), tempC, room.light ? "ON" : "OFF", room.fan ? "ON" : "OFF");
  }
  delay(50);
}
