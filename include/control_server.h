/**
 * @file control_server.h
 * @brief Interface do servidor de controle do robô.
 *
 * Define a estrutura dos comandos de movimentação e disponibiliza
 * funções para inicialização e processamento do servidor WebSocket.
 */

#pragma once

/**
 * @struct RobotControlCommand
 * @brief Representa um comando de movimentação do robô.
 *
 * Os eixos possuem valores nominalmente compreendidos entre
 * -1.0 e 1.0.
 *
 * A combinação dos dois eixos determina os comandos individuais
 * dos motores esquerdo e direito.
 */
struct RobotControlCommand {
  float x;
  float y;
};

/**
 * @brief Tipo do callback responsável pelo tratamento dos comandos.
 *
 * Define um ponteiro para uma função que recebe uma referência
 * constante para uma estrutura RobotControlCommand.
 *
 * Permite encaminhar os comandos recebidos sem criar uma
 * dependência direta entre o servidor e o módulo de motores.
 */
using RobotControlCommandHandler = void (*)(const RobotControlCommand& command);

/**
 * @brief Inicializa o servidor WebSocket de controle.
 *
 * Registra a função responsável pelo processamento dos comandos
 * e configura o tratamento dos eventos WebSocket.
 *
 * @param handler Callback executado ao receber um comando válido.
 *
 * @return true se a rotina de inicialização foi concluída.
 * @return false se o callback fornecido for inválido.
 */
bool controlServerBegin(RobotControlCommandHandler handler);

/**
 * @brief Processa os eventos pendentes do servidor de controle.
 *
 * Deve ser executada periodicamente no laço principal para
 * permitir o processamento de conexões, desconexões e mensagens.
 */
void controlServerHandle();
