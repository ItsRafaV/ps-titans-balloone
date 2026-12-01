#include "access_point.h"

#include <Arduino.h>
#include <WiFi.h>

static const char* AP_SSID = "Balloone_01";
static const char* AP_PASSWORD = "khU54J3u";
static constexpr int WIFI_CHANNEL = 1;
static constexpr int MAX_WIFI_CLIENTS = 1;

bool accessPointBegin() {
    if (!WiFi.mode(WIFI_AP)) {
        Serial.println("Falha ao configurar o modo de ponto de acesso Wi-Fi.");
        return false;
    }

    if (!WiFi.softAP(AP_SSID, AP_PASSWORD, WIFI_CHANNEL, false, MAX_WIFI_CLIENTS)) {
        Serial.println("Falha ao iniciar o ponto de acesso Wi-Fi.");
        return false;
    }

    WiFi.setSleep(false);

    Serial.printf("Ponto de acesso \"%s\" iniciado\n", AP_SSID);
    return true;
}
