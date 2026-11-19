#include "motor.h"

static Servo escA;
static Servo escB;
static Servo escC;
static Servo escD;

// ---------- Внутренние утилиты ----------

static void setBidirImpl(Servo &s, int value, const char *name) {
  if (value == 0) {
    s.writeMicroseconds(NEUTRAL);
    Serial.print(name);
    Serial.println(": СТОП (нейтраль)");
    return;
  }
  if (value < MIN_US || value > MAX_US) {
    Serial.print(name);
    Serial.println(": вне диапазона (1000..2000)");
    return;
  }
  s.writeMicroseconds(value);
  Serial.print(name);
  Serial.print(": газ = ");
  Serial.println(value);
}

static void setSimonKImpl(Servo &s, int value, const char *name) {
  if (value == 0) {
    s.writeMicroseconds(SIMONK_STOP);
    Serial.print(name);
    Serial.println(": СТОП");
    return;
  }
  if (value < MIN_US || value > MAX_US) {
    Serial.print(name);
    Serial.println(": вне диапазона (1000..2000)");
    return;
  }
  int us = constrain(value, SIMONK_STOP, SIMONK_FULL);
  s.writeMicroseconds(us);
  Serial.print(name);
  Serial.print(": газ = ");
  Serial.println(us);
}

// ---------- Публичный API ----------

void motorsInit() {
  escA.attach(PIN_A, MIN_US, MAX_US);
  escB.attach(PIN_B, MIN_US, MAX_US);
  escC.attach(PIN_C, MIN_US, MAX_US);
  escD.attach(PIN_D, MIN_US, MAX_US);

  escA.writeMicroseconds(NEUTRAL);
  escB.writeMicroseconds(NEUTRAL);
  escC.writeMicroseconds(SIMONK_ARM);
  escD.writeMicroseconds(SIMONK_ARM);
}

void motorsWaitReady() {
  escA.writeMicroseconds(NEUTRAL);
  escB.writeMicroseconds(NEUTRAL);
  escC.writeMicroseconds(SIMONK_ARM);
  escD.writeMicroseconds(SIMONK_ARM);
  delay(3000);
}

void motorsArmSimonK() {
  Serial.println("SimonK: армнг (мин. газ 2 сек)...");
  escC.writeMicroseconds(SIMONK_ARM);
  escD.writeMicroseconds(SIMONK_ARM);
  delay(2000);
  escC.writeMicroseconds(SIMONK_STOP);
  escD.writeMicroseconds(SIMONK_STOP);
  Serial.println("SimonK: готов.");
}

void motorsAllStop() {
  escA.writeMicroseconds(NEUTRAL);
  escB.writeMicroseconds(NEUTRAL);
  escC.writeMicroseconds(SIMONK_STOP);
  escD.writeMicroseconds(SIMONK_STOP);
  Serial.println("ALL: СТОП");
}

void motorSetBidir(char which, int value) {
  if (which == 'A')      setBidirImpl(escA, value, "A");
  else if (which == 'B') setBidirImpl(escB, value, "B");
  else {
    Serial.print(which);
    Serial.println(": не bidirectional мотор");
  }
}

void motorSetSimonK(char which, int value) {
  if (which == 'C')      setSimonKImpl(escC, value, "C");
  else if (which == 'D') setSimonKImpl(escD, value, "D");
  else {
    Serial.print(which);
    Serial.println(": не SimonK мотор");
  }
}

void motorsSetAll(int value) {
  if (value == 0) {
    motorsAllStop();
    return;
  }
  if (value < MIN_US || value > MAX_US) {
    Serial.println("ALL: вне диапазона");
    return;
  }
  escA.writeMicroseconds(value);
  escB.writeMicroseconds(value);
  escC.writeMicroseconds(constrain(value, SIMONK_STOP, SIMONK_FULL));
  escD.writeMicroseconds(constrain(value, SIMONK_STOP, SIMONK_FULL));
  Serial.print("ALL: ");
  Serial.println(value);
}