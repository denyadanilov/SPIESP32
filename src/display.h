#ifndef DISPLAY_H
#define DISPLAY_H

#include "climate_station_data.h"
#include "ssd1306.h"

typedef ssd1306_handle_t display_handle_t;

void display_init(display_handle_t* handle);
void display_show_text(display_handle_t handle, const char* text);
void display_show_climate(display_handle_t handle,
                          const climate_station_data_t* data);

#endif