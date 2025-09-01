#ifndef ELMOS_LIGHTEVENT_H
#define ELMOS_LIGHTEVENT_H

#ifndef LIGHT_PIN
#define LIGHT_PIN 1
#endif

void initLightEventDetector() {
  pinMode(LIGHT_PIN, INPUT);
}

bool isLightOn() {
  int status = digitalRead(LIGHT_PIN);
  if (status == HIGH) {
    return false;
  }
  return true;
}

#endif