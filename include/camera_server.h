/**
 * @file camera_server.h
 * @brief Interface do módulo de captura e transmissão de vídeo.
 *
 * Disponibiliza a função responsável pela inicialização
 * da câmera embarcada e do servidor de transmissão MJPEG.
 */

#pragma once

/**
 * @brief Inicializa a câmera e o servidor de transmissão de vídeo.
 *
 * Configura os GPIOs, os parâmetros de captura e os buffers
 * utilizados pela câmera.
 *
 * Inicializa um servidor HTTP responsável pela transmissão
 * contínua das imagens capturadas no formato MJPEG.
 *
 * @return true se a câmera e o servidor foram inicializados.
 * @return false se ocorreu uma falha durante a inicialização.
 */
bool cameraServerBegin();
