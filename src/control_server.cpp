#include "control_server.h"
#include "connection_fsm.h"

#include <Arduino.h>
#include <WebSocketsServer.h>
#include <WiFi.h>
#include <cmath>
#include <cstdlib>
#include <cstring>

static constexpr uint16_t CONTROL_SERVER_PORT = 82;
static constexpr size_t MAX_COMMAND_LENGTH = 32;

static WebSocketsServer controlServer(CONTROL_SERVER_PORT);
static RobotControlCommandHandler commandHandler = nullptr;

static bool parseAxis(const char* value, float & axis) {
    char* end = nullptr;
    axis = strtof(value, &end);

    return end != value && *end == '\0' && std::isfinite(axis);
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

static void onWebSocketEvent(uint8_t client, WStype_t type,
    uint8_t* payload, size_t length) {
    switch (type) {
    case WStype_CONNECTED:
        Serial.printf("Cliente de controle conectado: %u\n", client);
        break;

    case WStype_DISCONNECTED:
        Serial.printf("Cliente de controle desconectado: %u\n", client);
        break;

    case WStype_TEXT: {
        RobotControlCommand command;
        if (!parseCommand(payload, length, command)) {
            return;
        }

        commandHandler(command);
        break;
    }

    default:
        break;
    }
}

bool controlServerBegin(RobotControlCommandHandler handler) {
    if (handler == nullptr) {
        Serial.println("Falha: manipulador de comandos do controle ausente.");
        return false;
    }

    commandHandler = handler;
    controlServer.begin();
    controlServer.onEvent(onWebSocketEvent);

    Serial.printf(
        "WebSocket de controle disponível em ws://%s:%u/\n",
        WiFi.softAPIP().toString().c_str(), CONTROL_SERVER_PORT
    );

    return true;
}

void controlServerHandle() {
    controlServer.loop();
    connectionStateSetControlConnected(controlServer.connectedClients() > 0);
}
