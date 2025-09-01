#ifndef ELMOS_TEMP_H
#define ELMOS_TEMP_H

#include "OneWireNg_CurrentPlatform.h"
#include "drivers/DSTherm.h"
#include "utils/Placeholder.h"

#ifndef OW_PIN
#define OW_PIN 2
#endif

#define PARASITE_PWR_ARG false

static Placeholder<OneWireNg_CurrentPlatform> ow;

void beginTemp() {
  new (&ow) OneWireNg_CurrentPlatform(OW_PIN, false);
}

float readTemp() {
  DSTherm drv(ow);
  drv.convertTempAll(DSTherm::MAX_CONV_TIME, PARASITE_PWR_ARG);

  static Placeholder<DSTherm::Scratchpad> scrpd;

  OneWireNg::ErrorCode ec = drv.readScratchpadSingle(scrpd);
  if (ec == OneWireNg::EC_SUCCESS) {
    long temp = scrpd->getTemp2();
    return ((float) temp / 16);
  }
  return 0.0;
}

#endif