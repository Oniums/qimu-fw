#include "thermal_indicator.h"
#include "ofk/services/hysteresis.h"

ofk_status thermal_indicator_init(thermal_indicator *app, ofk_temperature sensor,
                                  ofk_indicator indicator, int32_t low_uc, int32_t high_uc)
{
    if (!app || !sensor.read_uc || !indicator.set || low_uc >= high_uc) {
        return OFK_INVALID;
    }
    ofk_status status = indicator.set(indicator.ctx, false);
    if (status == OFK_OK) {
        *app = (thermal_indicator){sensor, indicator, low_uc, high_uc, false};
    }
    return status;
}

ofk_status thermal_indicator_step(thermal_indicator *app)
{
    if (!app || !app->sensor.read_uc || !app->indicator.set) {
        return OFK_INVALID;
    }
    int32_t temperature_uc;
    ofk_status status = app->sensor.read_uc(app->sensor.ctx, &temperature_uc);
    if (status != OFK_OK) {
        return status;
    }
    bool next = ofk_hysteresis_next(temperature_uc, app->low_uc, app->high_uc, app->on);
    status = app->indicator.set(app->indicator.ctx, next);
    if (status == OFK_OK) {
        app->on = next;
    }
    return status;
}
