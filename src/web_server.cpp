#include "web_server.h"
#include <WebServer.h>
#include <LittleFS.h>

static WebServer server(80);

void webServerBegin() {
  LittleFS.begin(true);
  server.serveStatic("/", LittleFS, "/index.html");
  server.serveStatic("/assets", LittleFS, "/assets");
  server.begin();
}

void webServerHandle() {
  server.handleClient();
}
