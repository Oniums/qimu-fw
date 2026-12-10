#include "ofk/services/hysteresis.h"

bool ofk_hysteresis_next(int32_t value, int32_t low, int32_t high, bool previous)
{
    if (value >= high) {
        return true;
    }
    if (value <= low) {
        return false;
    }
    return previous;
}
