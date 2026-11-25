#include "access_point.h"

#include <Arduino.h>
#include <WiFi.h>

static const char* AP_SSID = "Balloone_01";
static const char* AP_PASSWORD = "khU54J3u";

bool accessPointBegin() {
    if (!WiFi.mode(WIFI_AP)) {
        Serial.println("Falha ao configurar o modo de ponto de acesso Wi-Fi.");
        return false;
    }

    if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) {
        Serial.println("Falha ao iniciar o ponto de acesso Wi-Fi.");
        return false;
    }

    WiFi.setSleep(false);

    Serial.printf("Ponto de acesso \"%s\" iniciado\n", AP_SSID);
    return true;
}
