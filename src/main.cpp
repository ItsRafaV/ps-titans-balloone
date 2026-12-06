/**
 * @file main.cpp
 * @brief Módulo principal do firmware do robô Titans Balloone.
 *
 * Responsável pela inicialização, integração e execução dos
 * diferentes módulos que compõem o sistema embarcado.
 *
 * O firmware realiza o controle remoto dos motores, o gerenciamento
 * da conexão e a transmissão de imagens da câmera através de uma
 * rede Wi-Fi disponibilizada pelo próprio ESP32.
 */

#include "engines.h"
#include "access_point.h"
#include "camera_server.h"
#include "control_server.h"
#include "web_server.h"
#include "connection_fsm.h"

#include <Arduino.h>

/**
 * @brief Inicializa os componentes do firmware.
 *
 * Inicializa a comunicação serial, a máquina de estados de conexão,
 * o ponto de acesso Wi-Fi, os servidores e o módulo de motores.
 *
 * Caso todos os módulos sejam inicializados com sucesso, o sistema
 * passa para o estado AGUARDANDO. Caso contrário, passa para FALHA.
 */
void setup() {
    Serial.begin(115200);

    connectionStateBegin();
    
    /*
     * Inicializa sequencialmente os módulos do firmware.
     *
     * A função onRobotCommand é registrada como callback do
     * servidor de controle, permitindo encaminhar os comandos
     * recebidos para o módulo de motores.
     */    
    if (accessPointBegin() && webServerBegin() && cameraServerBegin() &&
        enginesBegin() && controlServerBegin(onRobotCommand)) {
        changeState(ConnectionState::AGUARDANDO);
    } else {
        changeState(ConnectionState::FALHA);
    }
}

/**
 * @brief Executa continuamente as rotinas principais do firmware.
 *
 * Responsável pelo processamento dos eventos de comunicação,
 * atualização da máquina de estados e supervisão dos motores.
 *
 * A transmissão de vídeo é gerenciada internamente pelo servidor
 * HTTP da câmera, não necessitando de uma chamada explícita
 * nesta função.
 */
void loop() {
    // Processa as requisições do servidor web.
    webServerHandle();

    // Processa os eventos e comandos recebidos via WebSocket.
    controlServerHandle();

    // Avalia possíveis transições na máquina de estados de conexão.
    connectionStateUpdate();

    // Verifica os comandos de movimentação.
    enginesHandle();

    delay(1);
}
