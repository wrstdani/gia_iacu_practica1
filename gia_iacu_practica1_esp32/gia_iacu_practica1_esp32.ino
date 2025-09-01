#include <Arduino.h>
#include "elmos_temp.h"
#include "elmos_wifi.h"
#include "elmos_mqtt.h"
#include "elmos_lightevent.h"

unsigned long previousMillis = 0;
unsigned long lightOnTime = 0;
bool previousLightOn;

void setup() {
  Serial.begin(9600);
  initLightEventDetector();
  initWiFi();
  connectMQTT();
  beginTemp();
  previousLightOn = isLightOn();
  if (previousLightOn) {
    publishMQTT("on;" + String(temperature), "outage");
  }
  else {
    publishMQTT("off;" + String(temperature), "outage");
  }
}

void loop() {
  float temperature = readTemp();
  publishMQTT(String(temperature), "battery_temp");

  unsigned long currentMillis = millis();

  bool currentLightOn = isLightOn();
  if (currentLightOn) {
    publishMQTT("on;" + String(temperature), "outage");
    lightOnTime += (currentMillis - previousMillis);
    publishMQTT(String(lightOnTime / 60000), "outage_duration");
    previousLightOn = true;
  }
  else if (!currentLightOn) {
    if (previousLightOn) {
      publishMQTT(String(lightOnTime / 60000), "outage_duration");
    }
    publishMQTT("off;" + String(temperature), "outage");
    previousLightOn = false;
    lightOnTime = 0;
  }
  previousMillis = currentMillis;
  Serial.println("Temperatura: " + String(temperature) + "ºC; Estado de la luz: " + (currentLightOn ? "Encendida" : "Apagada"));
  delay(3000);
}
