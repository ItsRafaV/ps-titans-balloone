/**
 * @file web_server.cpp
 * @brief Implementação do servidor web embarcado.
 *
 * Responsável pela disponibilização dos arquivos estáticos
 * que compõem a interface de controle do robô.
 *
 * Os arquivos são armazenados na memória flash do ESP32,
 * utilizando o sistema de arquivos LittleFS, e disponibilizados
 * aos dispositivos conectados através do protocolo HTTP.
 *
 * Este módulo é independente dos servidores responsáveis
 * pela transmissão de vídeo e pela recepção dos comandos
 * de movimentação.
 */

#include "web_server.h"

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

/*
 * Instância do servidor HTTP responsável pela disponibilização
 * da interface web do robô. Utiliza a porta 80.
 */
static WebServer server(80);

bool webServerBegin() {
    if (!LittleFS.begin(true)) {
        Serial.println("Falha ao montar o sistema de arquivos LittleFS.");
        return false;
    }

    server.serveStatic("/", LittleFS, "/index.html");
    server.serveStatic("/assets", LittleFS, "/assets");
    server.begin();

    Serial.printf(
        "Servidor web disponível em http://%s/\n",
        WiFi.softAPIP().toString().c_str()
    );

    return true;
}

void webServerHandle() {
    server.handleClient();
}
