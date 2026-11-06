#pragma once

struct RobotControlCommand {
  float x;
  float y;
};

using RobotControlCommandHandler = void (*)(const RobotControlCommand& command);

void controlServerBegin();
void controlServerHandle();
void controlServerSetCommandHandler(RobotControlCommandHandler handler);
RobotControlCommand controlServerGetCommand();
