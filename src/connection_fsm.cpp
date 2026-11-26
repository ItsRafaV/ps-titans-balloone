#include "connection_fsm.h"

#include <Arduino.h>

static constexpr uint8_t CONNECTED_STATE_LED_PIN = 15;

static ConnectionState currentState;
static bool controlConnected = false;

void connectionStateBegin() {
    pinMode(CONNECTED_STATE_LED_PIN, OUTPUT);
    controlConnected = false;
    changeState(ConnectionState::INICIALIZANDO);
}

void connectionStateUpdate() {
    if (controlConnected &&
        (currentState == ConnectionState::CONECTANDO ||
         currentState == ConnectionState::RECONECTANDO)) {
        changeState(ConnectionState::CONECTADO);
    } else if (!controlConnected && currentState == ConnectionState::CONECTADO) {
        changeState(ConnectionState::RECONECTANDO);
    }
}

void connectionStateSetControlConnected(bool connected) {
    controlConnected = connected;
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
