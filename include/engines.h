/**
 * @file engines.h
 * @brief Interface do módulo de controle dos motores.
 *
 * Disponibiliza funções para inicialização, acionamento,
 * supervisão e parada dos motores do robô.
 *
 * O controle utiliza uma configuração de tração diferencial
 * em malha aberta, com acionamento através de sinais PWM.
 */

#pragma once

#include "control_server.h"

/**
 * @brief Inicializa os periféricos utilizados pelos motores.
 *
 * Configura os GPIOs associados aos sinais PWM e, em caso
 * de sucesso, inicializa ambos os motores parados.
 *
 * @return true se todos os GPIOs foram configurados.
 * @return false se ocorreu uma falha na configuração do PWM.
 */
bool enginesBegin();

/**
 * @brief Callback responsável pelo recebimento dos comandos.
 *
 * Encaminha os eixos presentes na estrutura RobotControlCommand
 * para a função responsável pelo controle diferencial.
 *
 * @param command Comando de movimentação recebido.
 */
void onRobotCommand(const RobotControlCommand& command);

/**
 * @brief Processa um comando de movimentação do robô.
 *
 * Realiza a mistura diferencial dos eixos, normalização,
 * aplicação da zona morta e acionamento dos motores.
 *
 * Também atualiza o instante de recebimento do último comando,
 * utilizado pelo mecanismo de segurança por timeout.
 *
 * @param x Componente de rotação.
 * @param y Componente de deslocamento longitudinal.
 *
 * @note Os valores dos eixos são nominalmente compreendidos
 * entre -1.0 e 1.0.
 */
void enginesControl(float x, float y);

/**
 * @brief Executa a supervisão periódica dos motores.
 *
 * Verifica o intervalo de tempo desde o último comando recebido.
 * Caso o limite configurado seja ultrapassado, interrompe
 * automaticamente o acionamento dos motores.
 *
 * Deve ser executada continuamente no laço principal.
 */
void enginesHandle();

/**
 * @brief Interrompe o acionamento dos motores.
 *
 * Define o PWM de todas as entradas dos motores como zero
 * e desativa a supervisão do comando anterior.
 */
void enginesStop();
