#ifndef DISPLAY_H
#define DISPLAY_H

#include "ssd1306.h"
#include "weather_station_data.h"

typedef ssd1306_handle_t display_handle_t;

void display_init(display_handle_t* handle);
void display_show_text(display_handle_t handle, const char* text);
void display_show_weather(display_handle_t handle,
                          const weather_station_data_t* data);

#endif