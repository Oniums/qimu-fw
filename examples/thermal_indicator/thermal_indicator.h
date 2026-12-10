#ifndef THERMAL_INDICATOR_H
#define THERMAL_INDICATOR_H

#include "ofk/device/temperature.h"
#include "ofk/device/indicator.h"

typedef struct {
    ofk_temperature sensor;
    ofk_indicator indicator;
    int32_t low_uc;
    int32_t high_uc;
    bool on;
} thermal_indicator;

/* Assigns app only after successfully switching the indicator off. */
ofk_status thermal_indicator_init(thermal_indicator *app, ofk_temperature sensor,
                                  ofk_indicator indicator, int32_t low_uc, int32_t high_uc);

/* Call once per sample. A failed operation leaves the last confirmed state intact. */
ofk_status thermal_indicator_step(thermal_indicator *app);

#endif
