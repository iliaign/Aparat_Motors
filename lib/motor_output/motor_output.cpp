#include "motor_output.h"
#include "motor.h"
#include <math.h>

static int lastA = -1, lastB = -1, lastC = -1, lastD = -1;

static int bidirPercentToUs(float pct) {
    int us = (int)lroundf(NEUTRAL + pct * 5.0f);
    if (us < MIN_US) us = MIN_US;
    if (us > MAX_US) us = MAX_US;
    return (us == NEUTRAL) ? 0 : us;
}

static int simonkPercentToUs(float pct) {
    if (pct <= 0.0f) return 0;
    if (pct > 100.0f) pct = 100.0f;
    return SIMONK_STOP + (int)lroundf(pct * (SIMONK_FULL - SIMONK_STOP) / 100.0f);
}

MotorCommands motorOutputCompute(const MixerOutput& m) {
    MotorCommands c;
    c.a = bidirPercentToUs(m.vertA);
    c.b = bidirPercentToUs(m.vertB);
    c.c = simonkPercentToUs(m.thrustC);
    c.d = simonkPercentToUs(m.thrustD);
    return c;
}

void motorOutputApply(const MixerOutput& m) {
    MotorCommands c = motorOutputCompute(m);

    if (c.a != lastA) { motorSetBidir('A', c.a);  lastA = c.a; }
    if (c.b != lastB) { motorSetBidir('B', c.b);  lastB = c.b; }
    if (c.c != lastC) { motorSetSimonK('C', c.c); lastC = c.c; }
    if (c.d != lastD) { motorSetSimonK('D', c.d); lastD = c.d; }
}

void motorOutputStop() {
    motorsAllStop();
    lastA = lastB = lastC = lastD = 0;
}