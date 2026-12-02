#ifndef MIXER_H
#define MIXER_H

#include "axes.h"

// Оси, нормализованные в -1..1 (с учётом центра и мёртвой зоны)
struct Normalized {
    float x = 0, y = 0, x2 = 0, y2 = 0;
};

// Результат микширования в ПРОЦЕНТАХ (уже с учётом лимита мощности)
struct MixerOutput {
    float thrustC = 0;  // SimonK C: 0..100
    float thrustD = 0;  // SimonK D: 0..100
    float vertA   = 0;  // bidir A: -100..100
    float vertB   = 0;  // bidir B: -100..100
};

class Mixer {
public:
    static constexpr float DEADZONE = 0.05f;

    static constexpr bool INVERT_VERT_A = false;
    static constexpr bool INVERT_VERT_B = false;

    // Установка откалиброванных центров (сырые значения АЦП)
    void setCenter(int x, int y, int x2, int y2) {
        cx = x; cy = y; cx2 = x2; cy2 = y2;
    }

    // Ограничение максимальной мощности, % (0..100)
    void setPowerLimit(float percent) {
        if (percent < 0.0f)   percent = 0.0f;
        if (percent > 100.0f) percent = 100.0f;
        limit = percent / 100.0f;
    }
    float getPowerLimit() const { return limit * 100.0f; }

    Normalized  normalize(const Axes::Data& d) const;
    MixerOutput mix(const Axes::Data& d) const;

private:
    int   cx = 2048, cy = 2048, cx2 = 2048, cy2 = 2048;
    float limit = 1.0f;   // множитель мощности 0..1

    static float norm(int raw, int center);
    static float clamp(float v, float lo, float hi);
};

#endif