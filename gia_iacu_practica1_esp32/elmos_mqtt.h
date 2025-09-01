#ifndef ELMOS_MQTT_H
#define ELMOS_MQTT_H

#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include <WiFi.h>
#include "elmos_wifi.h"

const char* mqttServer = "192.168.0.30";
const int mqttPort = 1883;

WiFiClient wifiClient;
Adafruit_MQTT_Client mqtt(&wifiClient, mqttServer, mqttPort);
Adafruit_MQTT_Publish publisher_battery_temp = Adafruit_MQTT_Publish(&mqtt, "elmos/battery_temp", MQTT_QOS_1);
Adafruit_MQTT_Publish publisher_outage = Adafruit_MQTT_Publish(&mqtt, "elmos/outage", MQTT_QOS_1);
Adafruit_MQTT_Publish publisher_outage_duration = Adafruit_MQTT_Publish(&mqtt, "elmos/outage_duration", MQTT_QOS_1);

void connectMQTT() {
  int8_t ret;

  if (mqtt.connected()) {
    return;
  }

  Serial.print("Connecting to MQTT...");
  while ((ret = mqtt.connect()) != 0) {
    Serial.println(mqtt.connectErrorString(ret));
    Serial.println("Retrying MQTT connection in 5 seconds...");
    mqtt.disconnect();
    delay(5000);
  }
}

bool publishMQTT(String msg, String topic) {
  int str_len = msg.length() + 1;
  char send[str_len];
  msg.toCharArray(send, str_len);
  connectMQTT();

  bool success;
  if (topic == "battery_temp") {
    success = publisher_battery_temp.publish(send);
  } else if (topic == "outage") {
    success = publisher_outage.publish(send);
  }
  else if (topic == "outage_duration") {
    success = publisher_outage_duration.publish(send);
  }

  if (success) {
    Serial.println("Message sent.");
  }
  else {
    Serial.println("Message couldn't be sent.");
  }

  return success;
}

#endif