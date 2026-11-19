/*
 * 4 мотора на ESP32:
 *   - Мотор A (pin 22): Bidirectional ESC
 *   - Мотор B (pin 23): Bidirectional ESC
 *   - Мотор C (pin 21): SimonK ESC
 *   - Мотор D (pin 19): SimonK ESC
 *
 * Управление через Serial Monitor (115200):
 *     A<знач>   — мотор A
 *     B<знач>   — мотор B
 *     C<знач>   — мотор C
 *     D<знач>   — мотор D
 *     ALL<знач> — все моторы
 *     STOP      — все моторы в стоп
 *     ARM       — повторное армирование SimonK
 *
 * Джойстик:
 *     UART RX: GPIO 16
 *     UART TX: GPIO 17
 *     BAUD: 115200
 *
 * Вывод данных джойстика: 1 раз в секунду.
 * Управление моторами от джойстика отсутствует.
 */

// ==========================================
// БИБЛИОТЕКИ
// ==========================================

#include <Arduino.h>
#include "joystick.h"

// ==========================================
// MOTOR CONTROL
// ==========================================

#if 1

#include "motor.h"

void setupMotors() {

    motorsInit();

    Serial.println("Держим нейтраль (A/B) и мин.газ (C/D).");
    Serial.println("Подавайте питание на ESC...");

    motorsWaitReady();

    motorsArmSimonK();

    Serial.println("Готово.");
}

void motorCommands() {

    if (Serial.available() <= 0) return;

    String cmd = Serial.readStringUntil('\n');

    cmd.trim();

    if (cmd.length() == 0) return;

    cmd.toUpperCase();

    // STOP
    if (cmd == "STOP") {
        motorsAllStop();
        return;
    }

    // ARM
    if (cmd == "ARM") {
        motorsArmSimonK();
        return;
    }

    // ALL<val>
    if (cmd.startsWith("ALL")) {

        int v = cmd.substring(3).toInt();

        motorsSetAll(v);

        return;
    }

    // A<val>, B<val>, C<val>, D<val>
    if (cmd.length() >= 2 &&
        (cmd[0] == 'A' || cmd[0] == 'B' ||
         cmd[0] == 'C' || cmd[0] == 'D')) {

        char which = cmd[0];

        int v = cmd.substring(1).toInt();

        if (which == 'A' || which == 'B') {
            motorSetBidir(which, v);
        }
        else {
            motorSetSimonK(which, v);
        }

        return;
    }

    Serial.println(
        "Неизвестная команда. Пример: "
        "A1600, B1450, C1500, D1500, "
        "ALL1500, STOP, ARM"
    );
}

#endif

// ==========================================
// JOYSTICK RECEIVER
// ==========================================

JoystickReceiver joystick;

bool previousConnectionState = false;

unsigned long lastStatusPrint = 0;

unsigned long lastJoystickPrint = 0;

const unsigned long CONNECTION_TIMEOUT = 300;

const unsigned long JOYSTICK_PRINT_INTERVAL = 10000;

// ==========================================
// SETUP
// ==========================================

void setup() {

    Serial.begin(115200);

    delay(500);

    Serial.println();
    Serial.println("======================================");
    Serial.println("              ESP32 #2");
    Serial.println("======================================");
    Serial.println("ROLE: JOYSTICK RECEIVER");
    Serial.println("MOTOR CONTROL: ENABLED");
    Serial.println("UART: Serial2");
    Serial.println("UART RX: GPIO 16");
    Serial.println("UART TX: GPIO 17");
    Serial.println("BAUD: 115200");
    Serial.println("======================================");

    // Инициализация приёмника джойстика
    joystick.begin(115200, 16, 17);

    Serial.println("[SYSTEM] Waiting for transmitter...");
    Serial.println("[SYSTEM] Waiting for joystick data...");

    // ======================================
    // MOTOR INITIALIZATION
    // ======================================

    #if 1

    setupMotors();

    #endif
}

// ==========================================
// LOOP
// ==========================================

void loop() {

    // ======================================
    // JOYSTICK DATA RECEIVING
    // ======================================

    if (joystick.update()) {

        // Вывод не чаще одного раза в секунду
        if (millis() - lastJoystickPrint >= JOYSTICK_PRINT_INTERVAL) {

            lastJoystickPrint = millis();

            JoystickReceiver::Data joy = joystick.getData();

            Serial.println("--------------------------------------");

            Serial.printf(
                "[RX] PACKET #%lu\n",
                joystick.getPacketCount()
            );

            Serial.printf("X  = %4d\n", joy.x);
            Serial.printf("Y  = %4d\n", joy.y);
            Serial.printf("X2 = %4d\n", joy.x2);
            Serial.printf("Y2 = %4d\n", joy.y2);

            Serial.println("[RX] DATA RECEIVED OK");
        }
    }

    // ======================================
    // CONNECTION CHECK
    // ======================================

    bool connectionState =
        joystick.isConnected(CONNECTION_TIMEOUT);

    if (connectionState != previousConnectionState) {

        if (connectionState) {

            Serial.println();
            Serial.println("[UART] CONNECTION RESTORED");
            Serial.println("[UART] TRANSMITTER ONLINE");

        }
        else {

            Serial.println();
            Serial.println("[UART] CONNECTION LOST!");
            Serial.println("[UART] NO FRESH DATA");
        }

        previousConnectionState = connectionState;
    }

    // ======================================
    // PERIODIC STATUS
    // ======================================

    if (millis() - lastStatusPrint >= 1000) {

        lastStatusPrint = millis();

        if (joystick.isConnected(CONNECTION_TIMEOUT)) {

            Serial.printf(
                "[STATUS] ONLINE | PACKETS: %lu | LAST RX: %lu ms\n",
                joystick.getPacketCount(),
                joystick.getLastPacketTime()
            );

        }
        else {

            Serial.println("[STATUS] WAITING FOR JOYSTICK DATA");
        }
    }

    // ======================================
    // MOTOR CONTROL
    // ONLY SERIAL MONITOR
    // ======================================

    #if 1

    motorCommands();

    #endif

    delay(1);
}