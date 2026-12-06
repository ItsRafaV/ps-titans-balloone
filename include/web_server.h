/**
 * @file web_server.h
 * @brief Interface do módulo de servidor web do robô.
 *
 * Disponibiliza as funções responsáveis pela inicialização
 * e pelo processamento das requisições do servidor HTTP.
 *
 * O servidor permite que dispositivos conectados ao ponto
 * de acesso Wi-Fi do ESP32 acessem a interface de controle
 * armazenada no sistema de arquivos LittleFS.
 */

#pragma once

/**
 * @brief Inicializa o servidor web do robô.
 *
 * Monta o sistema de arquivos LittleFS, configura as rotas
 * de acesso aos arquivos estáticos e inicia o servidor HTTP.
 *
 * @return true se a rotina de inicialização foi concluída.
 * @return false se ocorreu uma falha na montagem do LittleFS.
 */
bool webServerBegin();

/**
 * @brief Processa as requisições HTTP recebidas pelo servidor.
 *
 * Deve ser executada continuamente no laço principal do
 * firmware para atender às requisições dos clientes conectados.
 */
void webServerHandle();
