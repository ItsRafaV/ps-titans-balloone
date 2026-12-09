/**
 * @file engines.cpp
 * @brief Implementação do controle diferencial dos motores.
 *
 * Responsável pela conversão dos comandos de movimentação
 * recebidos pelo servidor de controle em sinais PWM.
 *
 * O módulo implementa:
 *
 * - Controle diferencial em malha aberta.
 * - Normalização proporcional dos comandos.
 * - Controle do sentido de rotação dos motores.
 * - Parada automática por ausência de comandos.
 *
 * Não existe realimentação da velocidade dos motores na
 * implementação. O controle é feito em malha aberta.
 */

#include "engines.h"

#include <Arduino.h>
#include "control_server.h"

static constexpr uint8_t LEFT_IN1 = 12;  ///< Pino IN1 de controle do motor esquerdo.
static constexpr uint8_t LEFT_IN2 = 13;  ///< Pino IN2 de controle do motor esquerdo.
static constexpr uint8_t RIGHT_IN1 = 32; ///< Pino IN1 de controle do motor direito.
static constexpr uint8_t RIGHT_IN2 = 33; ///< Pino IN2 de controle do motor direito.

/*
 * Vetor contendo todos os GPIOs utilizados no acionamento
 * dos motores.
 */
static constexpr uint8_t MOTOR_PINS[] = {
    LEFT_IN1,
    LEFT_IN2,
    RIGHT_IN1,
    RIGHT_IN2
};

// Frequência dos sinais PWM, em Hz.
static constexpr uint32_t PWM_FREQUENCY = 15000;

// Resolução dos sinais PWM, em bits.
static constexpr uint8_t PWM_RESOLUTION = 8;

// Maior valor de duty cycle representável com resolução de 8 bits.
static constexpr uint32_t MAX_DUTY = 255;

/*
 * Valor base utilizado no cálculo do duty cycle para comandos
 * não nulos.
 *
 * Tem como objetivo evitar o acionamento dos motores com
 * valores de PWM muito baixos, potencialmente insuficientes
 * para produzir movimento.
 */
static constexpr uint32_t MIN_DUTY = 120;

/*
 * Intervalo máximo permitido entre comandos consecutivos,
 * expresso em milissegundos.
 *
 * Caso esse intervalo seja ultrapassado, os motores são
 * automaticamente desativados.
 */
static constexpr uint32_t COMMAND_TIMEOUT_MS = 500;

/*
 * Limiar da zona morta aplicada aos comandos dos motores.
 *
 * Comandos com magnitude inferior a esse valor são
 * considerados nulos.
 */
static constexpr float DEADBAND = 0.10f;

// Instante, em milissegundos, do último comando processado.
static uint32_t lastCommandMs = 0;

/*
 * Indica se existe um comando cuja validade temporal
 * deve ser supervisionada.
 *
 * Não representa necessariamente que os motores estejam
 * em movimento.
 */
static bool commandActive = false;

/**
 * @brief Converte um comando normalizado em sinais PWM.
 *
 * A magnitude do comando determina o duty cycle aplicado,
 * enquanto seu sinal determina o sentido de rotação.
 *
 * @param pinA GPIO associado à primeira entrada do motor.
 * @param pinB GPIO associado à segunda entrada do motor.
 * @param speed Comando normalizado entre -1.0 e 1.0.
 */
static void writeMotor(uint8_t pinA, uint8_t pinB, float speed) {
    uint32_t duty = 0;

    if (speed != 0.0f) {
        duty = MIN_DUTY + lroundf(fabsf(speed) * (MAX_DUTY - MIN_DUTY));
    }

    // Define o sentido de rotação do motor:
    ledcWrite(pinA, speed > 0.0f ? duty : 0);
    ledcWrite(pinB, speed < 0.0f ? duty : 0);
}

void onRobotCommand(const RobotControlCommand & command) {
    enginesControl(command.x, command.y);
}

void enginesControl(float x, float y) {
    float left = y + x;
    float right = y - x;

    const float largest = fmaxf(fabsf(left), fabsf(right));
    if (largest > 1.0f) {
        left /= largest;
        right /= largest;
    }

    if (fabsf(left) < DEADBAND) left = 0.0f;
    if (fabsf(right) < DEADBAND) right = 0.0f;

    writeMotor(LEFT_IN1, LEFT_IN2, left);
    writeMotor(RIGHT_IN1, RIGHT_IN2, right);

    lastCommandMs = millis();
    commandActive = true;
}

void enginesStop() {
    writeMotor(LEFT_IN1, LEFT_IN2, 0.0f);
    writeMotor(RIGHT_IN1, RIGHT_IN2, 0.0f);

    // Desativa a supervisão temporal.
    commandActive = false;
}

bool enginesBegin() {
    /*
     * Percorre todos os GPIOs utilizados pelos motores
     * e associa cada um deles a uma saída PWM.
     *
     * A função ledcAttach() configura a frequência e
     * a resolução do PWM, selecionando automaticamente
     * um canal disponível.
     */
    for (const uint8_t pin : MOTOR_PINS) {
        if (!ledcAttach(pin, PWM_FREQUENCY, PWM_RESOLUTION)) {
            Serial.println("Falha ao configurar PWM dos motores.");
            return false;
        }
    }

    enginesStop();
    return true;
}

void enginesHandle() {
    if (commandActive && millis() - lastCommandMs > COMMAND_TIMEOUT_MS) {
        Serial.println("[ENGINES] PARADA FORÇADA");

        enginesStop();
    }
}
