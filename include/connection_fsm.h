#pragma once

enum ConnectionState {
    INICIALIZANDO,
    CONECTANDO,
    CONECTADO,
    RECONECTANDO,
    FALHA
};

void connectionStateBegin();
void connectionStateUpdate();
void connectionStateSetControlConnected(bool connected);
ConnectionState getState();
bool isConnected();
void changeState(ConnectionState newState);
