/**
 * @file control_server.cpp
 * @brief Implementação do servidor WebSocket de controle.
 *
 * Responsável pela comunicação entre o dispositivo operador
 * e o firmware do robô.
 *
 * Recebe comandos de movimentação no formato textual "x,y",
 * realiza sua validação e encaminha os valores interpretados
 * ao callback registrado durante a inicialização.
 *
 * Também informa à máquina de estados a ocorrência de eventos
 * de conexão e desconexão.
 */

#include "control_server.h"
#include "connection_fsm.h"

#include <Arduino.h>
#include <WebSocketsServer.h>
#include <WiFi.h>
#include <cmath>
#include <cstdlib>
#include <cstring>

// Porta TCP utilizada pelo servidor WebSocket de controle.
static constexpr uint16_t CONTROL_SERVER_PORT = 82;

// Capacidade do buffer utilizado para interpretar os comandos.
// Um byte é reservado para o terminador nulo da string.
static constexpr size_t MAX_COMMAND_LENGTH = 32;

// Instância do servidor WebSocket responsável pela recepção
// dos comandos de movimentação.
static WebSocketsServer controlServer(CONTROL_SERVER_PORT);

// Ponteiro para a função responsável pelo processamento
// dos comandos válidos recebidos pelo servidor.
static RobotControlCommandHandler commandHandler = nullptr;

/**
 * @brief Converte uma representação textual em um valor numérico.
 *
 * @param value String contendo o valor a ser convertido.
 * @param axis Referência na qual será armazenado o valor convertido.
 *
 * @return true se o valor é válido.
 * @return false se a conversão falhou ou o valor é inválido.
 */
static bool parseAxis(const char* value, float & axis) {
    char* end = nullptr;
    axis = strtof(value, &end);

    return end != value && *end == '\0' && std::isfinite(axis);
}

/**
 * @brief Interpreta e valida um comando de movimentação.
 *
 * O protocolo utiliza mensagens textuais no formato "x,y"
 *
 * A função verifica o comprimento da mensagem, identifica
 * o separador e converte os dois eixos em valores numéricos.
 *
 * @param payload Ponteiro para os dados recebidos.
 * @param length Quantidade de bytes recebidos.
 * @param command Estrutura na qual os eixos serão armazenados.
 *
 * @return true se o comando foi interpretado corretamente.
 * @return false se a mensagem possui formato inválido.
 */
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

/**
 * @brief Callback responsável pelos eventos do servidor WebSocket.
 *
 * Trata eventos de conexão, desconexão e recebimento de mensagens.
 *
 * Mensagens válidas são encaminhadas ao callback de controle.
 * Mensagens inválidas são descartadas.
 *
 * @param client Identificador do cliente associado ao evento.
 * @param type Tipo do evento WebSocket recebido.
 * @param payload Ponteiro para os dados recebidos.
 * @param length Quantidade de bytes presentes no payload.
 *
 * @note O identificador do cliente não é utilizado na
 * implementação atual.
 */
static void onWebSocketEvent(uint8_t client, WStype_t type,
    uint8_t* payload, size_t length) {
    switch (type) {
    case WStype_CONNECTED:
        connectionStateSetControlConnected(true);
        break;

    case WStype_DISCONNECTED:
        connectionStateSetControlConnected(false);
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

    // Armazena o callback fornecido pelo módulo principal.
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
}
