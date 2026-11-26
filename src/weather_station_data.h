#ifndef WEATHER_STATION_DATA_H
#define WEATHER_STATION_DATA_H

#include <stdint.h>

typedef struct {
    float temperature;
    float humidity;
    float pressure;
    uint32_t date;
    uint32_t time;
} weather_station_data_t;

#endif