#include "mixer.h"
#include <math.h>

float Mixer::clamp(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// raw -> -1..1 относительно центра. Верхняя и нижняя половины
// масштабируются отдельно, чтобы при смещённом центре крайние
// положения всё равно давали ровно ±1.
float Mixer::norm(int raw, int center) {
    float diff = (float)(raw - center);
    float span = (diff >= 0) ? (float)(4095 - center) : (float)center;
    if (span < 1.0f) span = 1.0f;

    float v = clamp(diff / span, -1.0f, 1.0f);
    float a = fabsf(v);
    if (a < DEADZONE) return 0.0f;

    float scaled = (a - DEADZONE) / (1.0f - DEADZONE);
    return v < 0 ? -scaled : scaled;
}

Normalized Mixer::normalize(const Axes::Data& d) const {
    Normalized n;
    n.x  = norm(d.x,  cx);
    n.y  = norm(d.y,  cy);
    n.x2 = norm(d.x2, cx2);
    n.y2 = norm(d.y2, cy2);
    return n;
}

MixerOutput Mixer::mix(const Axes::Data& d) const {
    MixerOutput out;
    Normalized n = normalize(d);

    // ---- Джойстик 1: маршевые SimonK ----
    // Y: суммарная тяга (только вперёд)
    float throttle = clamp(n.y, 0.0f, 1.0f) * 100.0f;
    // X: смещение тяги между двигателями
    float balance  = n.x;

    out.thrustC = clamp(throttle * (1.0f + balance), 0.0f, 100.0f);
    out.thrustD = clamp(throttle * (1.0f - balance), 0.0f, 100.0f);

    // ---- Джойстик 2: вертикальные bidir ----
    // X: погружение / всплытие
    float vert = n.x2 * 100.0f;
    out.vertA = INVERT_VERT_A ? -vert : vert;
    out.vertB = INVERT_VERT_B ? -vert : vert;

    // ---- Общее ограничение мощности ----
    out.thrustC *= limit;
    out.thrustD *= limit;
    out.vertA   *= limit;
    out.vertB   *= limit;

    return out;
}