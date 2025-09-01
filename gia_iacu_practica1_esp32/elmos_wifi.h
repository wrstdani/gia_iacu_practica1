#ifndef ELMOS_WIFI_H
#define ELMOS_WIFI_H

#include <WiFi.h>



#ifndef WIFI_SSID
#define WIFI_SSID "LowiF4B0" // Valor por defecto, sobreescribir en build
#endif
#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "3L3Kn0R-290608" // Valor por defecto, sobreescribir en build
#endif

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
*/

void initWiFi() {
  WiFi.mode(WIFI_STA);
  delay(100);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println();
  Serial.println(WiFi.localIP());
}

String getMacAddr() {
  return WiFi.macAddress();
}

#endif
