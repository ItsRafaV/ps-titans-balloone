#include "engines.h"

#include <Arduino.h>
#include <math.h>
#include "control_server.h"

static constexpr uint8_t LEFT_IN1 = 13;
static constexpr uint8_t LEFT_IN2 = 14;
static constexpr uint8_t RIGHT_IN1 = 32;
static constexpr uint8_t RIGHT_IN2 = 33;
static constexpr uint8_t MOTOR_PINS[] = {
    LEFT_IN1,
    LEFT_IN2,
    RIGHT_IN1,
    RIGHT_IN2
};

static constexpr uint32_t PWM_FREQUENCY = 15000;
static constexpr uint8_t PWM_RESOLUTION = 8;
static constexpr uint32_t MAX_DUTY = 255;
static constexpr uint32_t MIN_DUTY = 120;
static constexpr uint32_t COMMAND_TIMEOUT_MS = 500;
static constexpr float DEADBAND = 0.10f;

static uint32_t lastCommandMs = 0;
static bool commandActive = false;

static void writeMotor(uint8_t pinA, uint8_t pinB, float speed) {
    uint32_t duty = 0;

    if (speed != 0.0f) {
        duty = MIN_DUTY + lroundf(fabsf(speed) * (MAX_DUTY - MIN_DUTY));
    }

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

    commandActive = false;
}

bool enginesBegin() {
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
