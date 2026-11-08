#pragma once

#include <Arduino.h>

enum ConnectionState {
    INICIALIZANDO,
    CONECTANDO,
    CONECTADO,
    RECONECTANDO,
    FALHA
};

void connectionStateBegin();
void connectionStateUpdate();
extern ConnectionState currentState;
ConnectionState getState();
bool isConnected();
void changeState(ConnectionState newState);
void handleInitializing();
void handleConnecting();
void handleConnected();
void handleReconnecting();