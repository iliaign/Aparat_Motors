#ifndef MOTOR_OUTPUT_H
#define MOTOR_OUTPUT_H

#include "mixer.h"

// Команды в микросекундах в формате motor.h:
// для A/B: 0 = нейтраль, для C/D: 0 = стоп
struct MotorCommands {
    int a = 0, b = 0, c = 0, d = 0;
};

// Проценты -> мкс (ничего не отправляет в моторы)
MotorCommands motorOutputCompute(const MixerOutput& m);

// Проценты -> мкс -> motor.h
void motorOutputApply(const MixerOutput& m);

// Аварийный стоп + сброс кэша
void motorOutputStop();

#endif