#pragma once
#include "control_server.h"

bool enginesBegin();
void onRobotCommand(const RobotControlCommand& command);
void enginesControl(float x, float y);
void enginesHandle();
void enginesStop();
