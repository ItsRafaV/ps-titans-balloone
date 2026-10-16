#include <Arduino.h>
#include "access_point.h"
#include "web_server.h"

void setup() {
  accessPointBegin();
  webServerBegin();
}

void loop() {
  webServerHandle();
  delay(1);
}
