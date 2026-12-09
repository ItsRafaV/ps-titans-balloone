/**
 * @file access_point.h
 * @brief Interface do módulo de ponto de acesso Wi-Fi.
 *
 * Disponibiliza a função responsável pela criação da rede
 * sem fio utilizada para comunicação com o robô.
 */

#pragma once

/**
 * @brief Inicializa o ponto de acesso Wi-Fi do ESP32.
 *
 * Configura o microcontrolador no modo Access Point e cria
 * uma rede Wi-Fi com os parâmetros definidos no módulo.
 *
 * @return true se o ponto de acesso foi iniciado com sucesso.
 * @return false se ocorreu uma falha durante a configuração.
 */
bool accessPointBegin();
