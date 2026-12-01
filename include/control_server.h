#pragma once

struct RobotControlCommand {
  float x;
  float y;
};

using RobotControlCommandHandler = void (*)(const RobotControlCommand& command);

bool controlServerBegin(RobotControlCommandHandler handler);
void controlServerHandle();
