#include "connection_fsm.h"
#include "access_point.h"
#include "camera_server.h"
#include "web_server.h"

#include <WiFi.h>

static constexpr uint8_t CONNECTED_STATE_LED_PIN = 27;

ConnectionState currentState;

void connectionStateBegin() {
    changeState(ConnectionState::INICIALIZANDO);
    pinMode(CONNECTED_STATE_LED_PIN, OUTPUT);
    digitalWrite(CONNECTED_STATE_LED_PIN, LOW);
}

void connectionStateUpdate() {
    switch (currentState) {
        case ConnectionState::INICIALIZANDO:
            handleInitializing();
            break;

        case ConnectionState::CONECTANDO:
            handleConnecting();
            break;

        case ConnectionState::CONECTADO:
            handleConnected();
            break;

        case ConnectionState::RECONECTANDO:
            handleReconnecting();
            break;
        
        default:
            break;
    }
}

ConnectionState getState() {
    return currentState;
}

bool isConnected() {
    return currentState == ConnectionState::CONECTADO;
}

void changeState(ConnectionState newState) {
    currentState = newState;

    digitalWrite(
        CONNECTED_STATE_LED_PIN,
        currentState == ConnectionState::CONECTADO ? HIGH : LOW
    );

    switch (currentState) {
        case ConnectionState::INICIALIZANDO:
            Serial.println("[Estado da Conexão] INICIALIZANDO");
            break;

        case ConnectionState::CONECTANDO:
            Serial.println("[Estado da Conexão] CONECTANDO");
            break;

        case ConnectionState::CONECTADO:
            Serial.println("[Estado da Conexão] CONECTADO");
            break;

        case ConnectionState::RECONECTANDO:
            Serial.println("[Estado da Conexão] RECONECTANDO");
            break;

        case ConnectionState::FALHA:
            Serial.println("[Estado da Conexão] FALHA");
            break;
    }
}

void handleInitializing() {
    Serial.println("[Estado da Conexão] Inicializando sistema...");
}

void handleConnecting() {
    if (WiFi.softAPgetStationNum() > 0) {
        changeState(ConnectionState::CONECTADO);
    }
}

void handleConnected() {
    if (WiFi.softAPgetStationNum() == 0) {
        changeState(ConnectionState::RECONECTANDO);
    }
}

void handleReconnecting() {
    if (WiFi.softAPgetStationNum() > 0) {
        changeState(ConnectionState::CONECTADO);
    }
}
