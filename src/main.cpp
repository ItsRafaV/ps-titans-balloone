#include <Arduino.h>
#include "access_point.h"
#include "camera_server.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  accessPointBegin();
  cameraServerBegin();
  webServerBegin();
}

void loop() {
  webServerHandle();
  delay(1);
}
