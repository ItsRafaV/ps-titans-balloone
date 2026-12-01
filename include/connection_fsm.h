#pragma once

enum ConnectionState {
    INICIALIZANDO,
    AGUARDANDO,
    CONECTADO,
    DESCONECTADO,
    FALHA
};

void connectionStateBegin();
void connectionStateUpdate();
void connectionStateSetControlConnected(bool connected);
ConnectionState getState();
bool isConnected();
void changeState(ConnectionState newState);
