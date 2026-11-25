#include "engines.h"
#include "access_point.h"
#include "camera_server.h"
#include "control_server.h"
#include "web_server.h"
#include "connection_fsm.h"

#include <Arduino.h>

void setup() {
    Serial.begin(115200);

    connectionStateBegin();
    
    if (accessPointBegin() && cameraServerBegin() && webServerBegin() && enginesBegin()) {
        changeState(ConnectionState::CONECTANDO);
        controlServerBegin();
        controlServerSetCommandHandler(onRobotCommand);
    } else {
        changeState(ConnectionState::FALHA);
    }
}

void loop() {
    connectionStateUpdate();
    webServerHandle();
    controlServerHandle();
    enginesHandle();
    delay(1);
}
