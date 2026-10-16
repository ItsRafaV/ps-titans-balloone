#include <Arduino.h>
#include "access_point.h"
#include "camera_server.h"
#include "web_server.h"

void setup() {
  accessPointBegin();
  cameraServerBegin();
  webServerBegin();
}

void loop() {
  webServerHandle();
  delay(1);
}
