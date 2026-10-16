#include "access_point.h"
#include <Arduino.h>
#include <WiFi.h>

static const char* AP_SSID = "Balloone_01";
static const char* AP_PASSWORD = "khU54J3u";

void accessPointBegin() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
}
