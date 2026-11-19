
#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>

class JoystickReceiver {
public:

    // Структура координат джойстиков
    struct Data {
        int x  = 2048;
        int y  = 2048;
        int x2 = 2048;
        int y2 = 2048;
    };

private:

    HardwareSerial* uart = nullptr;

    Data values;

    char buffer[64];
    uint8_t bufferIndex = 0;
    bool bufferOverflow = false;

    bool hasData = false;

    unsigned long lastPacketTime = 0;
    unsigned long packetCount = 0;

    bool parsePacket(const char* line);

public:

    // Инициализация UART
    void begin(
        uint32_t baud = 115200,
        int rxPin = 16,
        int txPin = 17
    );

    // Обработка входящих данных
    // true = получен новый корректный пакет
    bool update();

    // Получение координат
    Data getData() const;

    // Проверка соединения
    bool isConnected(
        unsigned long timeout = 300
    ) const;

    // Получение времени с последнего пакета
    unsigned long getLastPacketTime() const;

    // Проверка получения хотя бы одного пакета
    bool hasReceivedData() const;

    // Количество принятых пакетов
    unsigned long getPacketCount() const;

};

#endif
