#include "engines.h"
#include <Arduino.h>
#include <math.h>

static constexpr uint8_t LEFT_IN1 = 13;
static constexpr uint8_t LEFT_IN2 = 14;
static constexpr uint8_t RIGHT_IN1 = 32;
static constexpr uint8_t RIGHT_IN2 = 33;

static constexpr uint8_t CHANNEL_LEFT_IN1 = 2;
static constexpr uint8_t CHANNEL_LEFT_IN2 = 3;
static constexpr uint8_t CHANNEL_RIGHT_IN1 = 4;
static constexpr uint8_t CHANNEL_RIGHT_IN2 = 5;

static constexpr uint32_t PWM_FREQUENCY = 15000;
static constexpr uint8_t PWM_RESOLUTION = 8;
static constexpr uint32_t COMMAND_TIMEOUT_MS = 250;

static uint32_t lastCommandMs = 0;
static bool commandActive = false;

static void writeMotor(uint8_t pinA, uint8_t pinB, float speed) {
  const uint32_t duty = static_cast<uint32_t>(lroundf(fabsf(speed) * 255.0f));

  if (speed > 0.0f) {
    ledcWrite(pinA, duty);
    ledcWrite(pinB, 0);
  } else if (speed < 0.0f) {
    ledcWrite(pinA, 0);
    ledcWrite(pinB, duty);
  } else {
    ledcWrite(pinA, 0);
    ledcWrite(pinB, 0);
  }
}

void enginesControl(float x, float y) {
  if (!isfinite(x) || !isfinite(y)) {
    enginesStop();
    return;
  }

  x = constrain(x, -1.0f, 1.0f);
  y = constrain(y, -1.0f, 1.0f);

  float left = y + x;
  float right = y - x;

  const float largest = fmaxf(fabsf(left), fabsf(right));
  if (largest > 1.0f) {
    left /= largest;
    right /= largest;
  }

  constexpr float deadband = 0.05f;
  if (fabsf(left) < deadband) left = 0.0f;
  if (fabsf(right) < deadband) right = 0.0f;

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

void enginesBegin() {
  const bool attached =
    ledcAttachChannel(LEFT_IN1, PWM_FREQUENCY, PWM_RESOLUTION, CHANNEL_LEFT_IN1) &&
    ledcAttachChannel(LEFT_IN2, PWM_FREQUENCY, PWM_RESOLUTION, CHANNEL_LEFT_IN2) &&
    ledcAttachChannel(RIGHT_IN1, PWM_FREQUENCY, PWM_RESOLUTION, CHANNEL_RIGHT_IN1) &&
    ledcAttachChannel(RIGHT_IN2, PWM_FREQUENCY, PWM_RESOLUTION, CHANNEL_RIGHT_IN2)
  ;

  if (!attached) {
    Serial.println("Falha ao configurar PWM dos motores.");
    return;
  }

  enginesStop();
}

void enginesHandle() {
  if (commandActive && millis() - lastCommandMs > COMMAND_TIMEOUT_MS) {
    enginesStop();
  }
}
