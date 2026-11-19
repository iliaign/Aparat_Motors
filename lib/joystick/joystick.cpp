
#include "joystick.h"
#include <stdio.h>

// ======================================
// ИНИЦИАЛИЗАЦИЯ
// ======================================

void JoystickReceiver::begin(
    uint32_t baud,
    int rxPin,
    int txPin
) {
    uart = &Serial2;

    uart->begin(
        baud,
        SERIAL_8N1,
        rxPin,
        txPin
    );

    bufferIndex = 0;
    bufferOverflow = false;

    hasData = false;
    packetCount = 0;

    Serial.println("[JOYSTICK] Receiver initialized");
    Serial.printf("[JOYSTICK] RX: GPIO %d\n", rxPin);
    Serial.printf("[JOYSTICK] TX: GPIO %d\n", txPin);
    Serial.printf("[JOYSTICK] Baud: %lu\n", baud);
}

// ======================================
// РАЗБОР ПАКЕТА
// ======================================

bool JoystickReceiver::parsePacket(const char* line) {

    int nx, ny, nx2, ny2;
    int consumed = 0;

    int result = sscanf(
        line,
        "%d,%d,%d,%d%n",
        &nx,
        &ny,
        &nx2,
        &ny2,
        &consumed
    );

    if (result != 4) {
        return false;
    }

    // Проверка лишних символов
    while (
        line[consumed] == ' ' ||
        line[consumed] == '\r' ||
        line[consumed] == '\t'
    ) {
        consumed++;
    }

    if (line[consumed] != '\0') {
        return false;
    }

    // Проверка диапазона ADC
    if (
        nx < 0 || nx > 4095 ||
        ny < 0 || ny > 4095 ||
        nx2 < 0 || nx2 > 4095 ||
        ny2 < 0 || ny2 > 4095
    ) {
        return false;
    }

    // Обновление координат
    values.x  = nx;
    values.y  = ny;
    values.x2 = nx2;
    values.y2 = ny2;

    lastPacketTime = millis();

    hasData = true;
    packetCount++;

    return true;
}

// ======================================
// ПРИЁМ UART
// ======================================

bool JoystickReceiver::update() {

    if (uart == nullptr) {
        return false;
    }

    bool packetReceived = false;

    while (uart->available()) {

        char c = uart->read();

        if (c == '\n') {

            if (!bufferOverflow && bufferIndex > 0) {

                buffer[bufferIndex] = '\0';

                if (parsePacket(buffer)) {
                    packetReceived = true;
                }
            }

            bufferIndex = 0;
            bufferOverflow = false;
        }

        else if (c != '\r') {

            if (!bufferOverflow) {

                if (bufferIndex < sizeof(buffer) - 1) {
                    buffer[bufferIndex++] = c;
                }
                else {
                    bufferOverflow = true;
                }
            }
        }
    }

    return packetReceived;
}

// ======================================
// ПОЛУЧЕНИЕ КООРДИНАТ
// ======================================

JoystickReceiver::Data JoystickReceiver::getData() const {
    return values;
}

// ======================================
// ПРОВЕРКА СОЕДИНЕНИЯ
// ======================================

bool JoystickReceiver::isConnected(
    unsigned long timeout
) const {

    return hasData &&
           (millis() - lastPacketTime <= timeout);
}

// ======================================
// ВРЕМЯ ПОСЛЕДНЕГО ПАКЕТА
// ======================================

unsigned long JoystickReceiver::getLastPacketTime() const {

    if (!hasData) {
        return 0;
    }

    return millis() - lastPacketTime;
}

// ======================================
// ПОЛУЧАЛИ ЛИ ДАННЫЕ
// ======================================

bool JoystickReceiver::hasReceivedData() const {
    return hasData;
}

// ======================================
// СЧЁТЧИК ПАКЕТОВ
// ======================================

unsigned long JoystickReceiver::getPacketCount() const {
    return packetCount;
}
