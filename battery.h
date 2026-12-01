#ifndef BATTERY_H
#define BATTERY_H

#include <stdint.h>

static inline double battery_voltage(uint16_t raw)
{
    return (raw >> 4) * 0.00125;
}

static inline double battery_soc(uint16_t raw)
{
    return raw / 256.0;
}

#endif
