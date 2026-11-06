#include <Arduino.h>
#include "access_point.h"
#include "camera_server.h"
#include "control_server.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  accessPointBegin();
  cameraServerBegin();
  webServerBegin();
  controlServerBegin();
}

void loop() {
  webServerHandle();
  controlServerHandle();
  delay(1);
}
