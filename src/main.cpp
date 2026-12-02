#include <Arduino.h>

#include "axes.h"
#include "protocol.h"

Protocol protocol;
Axes axes;

unsigned long lastPrint = 0;
const unsigned long PRINT_INTERVAL = 500;

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("\n=== UART RECEIVER ===");

    protocol.begin();

    Serial.printf("[PROTOCOL] RX=%d baud=%lu\n",
                  Protocol::RX_PIN, (unsigned long)Protocol::BAUD);
}

void loop() {
    protocol.poll(axes);

    unsigned long now = millis();
    if (now - lastPrint >= PRINT_INTERVAL) {
        lastPrint = now;

        Serial.printf("X=%4d  Y=%4d  X2=%4d  Y2=%4d\n",
                      axes.getX(), axes.getY(),
                      axes.getX2(), axes.getY2());
    }
}