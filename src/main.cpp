#include <Arduino.h>
#include "engines.h"
#include "access_point.h"
#include "camera_server.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);
  enginesBegin();
  accessPointBegin();
  cameraServerBegin();
  webServerBegin();
}

void loop() {
  webServerHandle();
  enginesHandle();
  delay(1);
}
