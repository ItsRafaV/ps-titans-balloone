/**
 * @file connection_fsm.h
 * @brief Interface da máquina de estados de conexão.
 *
 * Define os estados operacionais relacionados à conexão do robô
 * e disponibiliza funções para gerenciamento e consulta desses
 * estados.
 */

#pragma once

/**
 * @enum ConnectionState
 * @brief Estados operacionais da conexão do robô.
 */
enum ConnectionState {
    INICIALIZANDO,  // Firmware em processo de inicialização.
    AGUARDANDO,     // Sistema disponível, aguardando conexão.
    CONECTADO,      // Conexão de controle estabelecida.
    DESCONECTADO,   // Conexão anteriormente estabelecida foi encerrada.
    FALHA           // Falha durante a inicialização do sistema.
};

/**
 * @brief Inicializa a máquina de estados.
 *
 * Configura o GPIO responsável pela sinalização visual e
 * define o estado inicial como INICIALIZANDO.
 */
void connectionStateBegin();

/**
 * @brief Atualiza a máquina de estados de conexão.
 *
 * Avalia a condição atual da conexão de controle e realiza
 * as transições de estado correspondentes.
 *
 * Deve ser executada periodicamente no laço principal.
 */
void connectionStateUpdate();

/**
 * @brief Atualiza a indicação de conexão do servidor de controle.
 *
 * Não realiza diretamente uma transição de estado. A condição
 * informada será posteriormente avaliada por connectionStateUpdate().
 *
 * @param connected true se a conexão foi estabelecida;
 *                  false se a conexão foi encerrada.
 */
void connectionStateSetControlConnected(bool connected);

/**
 * @brief Retorna o estado atual da máquina de estados.
 *
 * @return Estado atual da conexão.
 */
ConnectionState getState();

/**
 * @brief Verifica se o robô está no estado CONECTADO.
 *
 * @return true se o estado atual é CONECTADO.
 * @return false caso contrário.
 */
bool isConnected();

/**
 * @brief Altera o estado atual da máquina de estados.
 *
 * Atualiza o estado interno, a sinalização visual por LED
 * e o registro de diagnóstico na comunicação serial.
 *
 * @param newState Novo estado a ser assumido pelo sistema.
 */
void changeState(ConnectionState newState);
