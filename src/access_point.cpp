/**
 * @file access_point.cpp
 * @brief Implementação do ponto de acesso Wi-Fi do robô.
 *
 * Responsável pela configuração e disponibilização de uma rede
 * Wi-Fi própria, permitindo a comunicação direta entre o ESP32
 * e o dispositivo utilizado pelo operador.
 *
 * Não é necessária a utilização de um roteador externo ou de
 * uma conexão com a internet.
 */

#include "access_point.h"

#include <Arduino.h>
#include <WiFi.h>

// Nome da rede Wi-Fi disponibilizada pelo robô.
static const char* AP_SSID = "Balloone_01";

static const char* AP_PASSWORD = "khU54J3u";

// Canal de frequência utilizado pela rede Wi-Fi.
static constexpr int WIFI_CHANNEL = 1;

// Número máximo de dispositivos conectados simultaneamente
// ao ponto de acesso.
static constexpr int MAX_WIFI_CLIENTS = 1;

bool accessPointBegin() {
    /*
     * Configura o ESP32 no modo Access Point.
     *
     * O microcontrolador disponibiliza uma rede à 
     * qual outros dispositivos podem se conectar.
     */
    if (!WiFi.mode(WIFI_AP)) {
        Serial.println("Falha ao configurar o modo de ponto de acesso Wi-Fi.");
        return false;
    }

    /*
     * Inicializa o ponto de acesso com os parâmetros definidos no início.
     * O parâmetro false mantêm o SSID visível.
     */
    if (!WiFi.softAP(AP_SSID, AP_PASSWORD, WIFI_CHANNEL, false, MAX_WIFI_CLIENTS)) {
        Serial.println("Falha ao iniciar o ponto de acesso Wi-Fi.");
        return false;
    }

    WiFi.setSleep(false);

    Serial.printf("Ponto de acesso \"%s\" iniciado\n", AP_SSID);
    return true;
}
