#include <Arduino.h>
#include "engines.h"
#include "access_point.h"
#include "camera_server.h"
#include "web_server.h"
#include "connection_fsm.h"

void setup() {
  Serial.begin(115200);
  enginesBegin();
  connectionStateBegin();
  if (accessPointBegin() && cameraServerBegin() && webServerBegin()){
    changeState(ConnectionState::CONECTANDO);
    
  } else {
    changeState(ConnectionState::FALHA);
  }
}

void loop() {
  connectionStateUpdate();
  webServerHandle();
  enginesHandle();
  delay(1);
}
