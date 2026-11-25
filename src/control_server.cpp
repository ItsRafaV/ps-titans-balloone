#include "control_server.h"

#include <Arduino.h>
#include <WebSocketsServer.h>
#include <WiFi.h>
#include <cmath>
#include <cstdlib>
#include <cstring>

static constexpr uint16_t CONTROL_SERVER_PORT = 82;
static constexpr uint32_t COMMAND_TIMEOUT_MS = 250;
static constexpr size_t MAX_COMMAND_LENGTH = 32;

static WebSocketsServer controlServer(CONTROL_SERVER_PORT);
static RobotControlCommand currentCommand = {0.0f, 0.0f};
static RobotControlCommandHandler commandHandler = nullptr;
static uint32_t lastCommandAt = 0;
static bool hasRecentCommand = false;

static void publishCommand(float x, float y) {
    currentCommand = {x, y};
    lastCommandAt = millis();
    hasRecentCommand = x != 0.0f || y != 0.0f;

    if (commandHandler != nullptr) {
        commandHandler(currentCommand);
    }
}

static bool parseAxis(const char* value, float & axis) {
    char* end = nullptr;
    axis = strtof(value, &end);

    return end != value && *end == '\0' && std::isfinite(axis) &&
        axis >= -1.0f && axis <= 1.0f;
}

static bool parseCommand(const uint8_t* payload, size_t length,
    RobotControlCommand & command) {
    if (length == 0 || length >= MAX_COMMAND_LENGTH) {
        return false;
    }

    char message[MAX_COMMAND_LENGTH];
    memcpy(message, payload, length);
    message[length] = '\0';

    char* separator = strchr(message, ',');
    if (separator == nullptr || separator == message ||
        separator[1] == '\0' || strchr(separator + 1, ',') != nullptr) {
        return false;
    }

    *separator = '\0';
    return parseAxis(message, command.x) &&
        parseAxis(separator + 1, command.y);
}

static void stopRobot() {
    publishCommand(0.0f, 0.0f);
    hasRecentCommand = false;
}

static void onWebSocketEvent(uint8_t client, WStype_t type,
    uint8_t* payload, size_t length) {
    switch (type) {
    case WStype_CONNECTED:
        stopRobot();
        Serial.printf("Cliente de controle conectado: %u\n", client);
        break;

    case WStype_DISCONNECTED:
        stopRobot();
        Serial.printf("Cliente de controle desconectado: %u\n", client);
        break;

    case WStype_TEXT: {
        RobotControlCommand command;
        if (!parseCommand(payload, length, command)) {
            controlServer.sendTXT(client, "ERR comando invalido; use x,y em [-1,1]");
            return;
        }

        publishCommand(command.x, command.y);
        controlServer.sendTXT(client, "OK");
        break;
    }

    default:
        break;
    }
}

void controlServerBegin() {
    controlServer.begin();
    controlServer.onEvent(onWebSocketEvent);

    Serial.printf(
        "WebSocket de controle disponível em ws://%s:%u/\n",
        WiFi.softAPIP().toString().c_str(), CONTROL_SERVER_PORT
    );
}

void controlServerHandle() {
    controlServer.loop();

    if (hasRecentCommand &&
        static_cast < uint32_t > (millis() - lastCommandAt) >= COMMAND_TIMEOUT_MS) {
        stopRobot();
        Serial.println("Comandos de controle expiraram; robô parado.");
    }
}

void controlServerSetCommandHandler(RobotControlCommandHandler handler) {
    commandHandler = handler;
    if (commandHandler != nullptr) {
        commandHandler(currentCommand);
    }
}

RobotControlCommand controlServerGetCommand() {
    return currentCommand;
}
