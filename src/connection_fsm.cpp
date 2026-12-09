/**
 * @file connection_fsm.cpp
 * @brief Implementação da máquina de estados finitos de conexão.
 *
 * Gerencia os estados operacionais do robô relacionados à
 * inicialização e à conexão com o dispositivo de controle.
 *
 * A máquina de estados utiliza os eventos do servidor WebSocket
 * para determinar se existe uma conexão de controle estabelecida.
 *
 * Também é responsável pela sinalização visual do estado de
 * conexão através de um LED.
 */

#include "connection_fsm.h"

#include <Arduino.h>

// GPIO responsável pelo LED indicador de conexão.
// O LED opera em lógica ativa baixa.
static constexpr uint8_t CONNECTED_STATE_LED_PIN = 15;

static ConnectionState currentState;
static bool controlConnected = false;

void connectionStateBegin() {
    pinMode(CONNECTED_STATE_LED_PIN, OUTPUT);
    controlConnected = false;

    // Define o estado inicial da máquina de estados.
    changeState(ConnectionState::INICIALIZANDO);
}

/**
 * @brief Avalia as condições de transição da máquina de estados.
 *
 * Transições implementadas:
 *
 * AGUARDANDO   -> CONECTADO
 * DESCONECTADO -> CONECTADO
 * CONECTADO    -> DESCONECTADO
 *
 * Os estados INICIALIZANDO e FALHA não possuem transições
 * automáticas nesta função.
 */
void connectionStateUpdate() {
    if (controlConnected &&
        (currentState == ConnectionState::AGUARDANDO ||
         currentState == ConnectionState::DESCONECTADO)) {
        changeState(ConnectionState::CONECTADO);
    } else if (!controlConnected && currentState == ConnectionState::CONECTADO) {
        changeState(ConnectionState::DESCONECTADO);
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

    /*
     * Atualiza o LED indicador de conexão.
     *
     * Como o LED opera em lógica ativa baixa:
     *
     * LOW  - LED aceso, indicando conexão estabelecida.
     * HIGH - LED apagado, indicando os demais estados.
     */
    digitalWrite(
        CONNECTED_STATE_LED_PIN,
        currentState == ConnectionState::CONECTADO ? LOW : HIGH
    );

    // Registra o novo estado na comunicação serial.
    switch (currentState) {
        case ConnectionState::INICIALIZANDO:
            Serial.println("[Estado da Conexão] INICIALIZANDO");
            break;

        case ConnectionState::AGUARDANDO:
            Serial.println("[Estado da Conexão] AGUARDANDO");
            break;

        case ConnectionState::CONECTADO:
            Serial.println("[Estado da Conexão] CONECTADO");
            break;

        case ConnectionState::DESCONECTADO:
            Serial.println("[Estado da Conexão] DESCONECTADO");
            break;

        case ConnectionState::FALHA:
            Serial.println("[Estado da Conexão] FALHA");
            break;
    }
}
