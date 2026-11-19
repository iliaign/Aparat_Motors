#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>
#include <ESP32Servo.h>

// ---- Пины ----
const int PIN_A = 19;   // bidirectional ESC #1
const int PIN_B = 26;   // bidirectional ESC #2
const int PIN_C = 25;   // SimonK ESC #1
const int PIN_D = 21;   // SimonK ESC #2

// ---- Значения ----
const int NEUTRAL   = 1500;   // нейтраль для bidirectional
const int MIN_US    = 1000;
const int MAX_US    = 2000;

// SimonK: стоп/арм — минимальный газ
const int SIMONK_ARM    = 1000;   // удержание для арминга
const int SIMONK_STOP   = 1060;   // фактический "стоп" (мёртвая зона ~1060)
const int SIMONK_FULL   = 1860;   // полный газ (по умолчанию)

// ---- Инициализация ----
void motorsInit();          // attach + первичная установка стоп/нейтраль
void motorsWaitReady();     // удержание стоп/нейтраль для инициализации ESC
void motorsArmSimonK();     // повторный армнг SimonK (2 сек на 1000 мкс)
void motorsAllStop();       // все в стоп (A/B -> 1500, C/D -> 1060)

// ---- Установка газа ----
void motorSetBidir(char which, int value);  // 'A' или 'B', value 1000..2000, 0 = нейтраль
void motorSetSimonK(char which, int value); // 'C' или 'D', value 1000..2000, 0 = стоп
void motorsSetAll(int value);               // одно значение всем (0 = стоп)

#endif