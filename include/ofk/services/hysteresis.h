#ifndef OFK_SERVICES_HYSTERESIS_H
#define OFK_SERVICES_HYSTERESIS_H

#include <stdbool.h>
#include <stdint.h>

/* Caller supplies low < high. Both thresholds are inclusive.
 * Values strictly between them retain the previous output. */
bool ofk_hysteresis_next(int32_t value, int32_t low, int32_t high, bool previous);

#endif
