#include "web_server.h"

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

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
