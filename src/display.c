#include "display.h"

#include <stdio.h>
#include <string.h>

#include "esp_err.h"
#include "esp_log.h"

#define CLK_PIN 17
#define DATA_PIN 16

static i2c_master_bus_handle_t i2c_handle;

static void display_large_line(display_handle_t handle, uint8_t page, char* line,
                               int length) {
  if (length < 0 || length > 8) {
    ESP_LOGW("display", "Measurement does not fit on display");
    memcpy(line, "OVERFLOW", 9);
    length = 8;
  }
  memset(line + length, ' ', 8 - length);
  line[8] = '\0';
  ESP_ERROR_CHECK(ssd1306_display_text_x2(handle, page, line, false));
}

void display_init(display_handle_t* handle) {
  ESP_ERROR_CHECK(handle != NULL ? ESP_OK : ESP_ERR_INVALID_ARG);

  const ssd1306_config_t ssd1306_config = I2C_SSD1306_128x64_CONFIG_DEFAULT;
  const i2c_master_bus_config_t bus_config = {
      .i2c_port = -1,
      .sda_io_num = DATA_PIN,
      .scl_io_num = CLK_PIN,
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .glitch_ignore_cnt = 7,
      .flags.enable_internal_pullup = true,
  };

  ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_handle));
  ESP_ERROR_CHECK(ssd1306_init(i2c_handle, &ssd1306_config, handle));
}

void display_show_text(display_handle_t handle, const char* text) {
  ESP_ERROR_CHECK(text != NULL ? ESP_OK : ESP_ERR_INVALID_ARG);
  ESP_ERROR_CHECK(ssd1306_clear_display(handle, false));
  ESP_ERROR_CHECK(ssd1306_display_text(handle, 0, text, false));
}

void display_show_climate(display_handle_t handle,
                          const climate_station_data_t* data) {
  ESP_ERROR_CHECK(data != NULL ? ESP_OK : ESP_ERR_INVALID_ARG);

  // Date is YYYYMMDD and time is HHMMSS.
  char line[17];
  snprintf(line, sizeof(line), "%04u-%02u-%02u      ",
           (unsigned)(data->date / 10000 % 10000),
           (unsigned)(data->date / 100 % 100), (unsigned)(data->date % 100));
  ESP_ERROR_CHECK(ssd1306_display_text(handle, 0, line, false));

  snprintf(line, sizeof(line), "%02u:%02u:%02u        ",
           (unsigned)(data->time / 10000 % 100),
           (unsigned)(data->time / 100 % 100), (unsigned)(data->time % 100));
  ESP_ERROR_CHECK(ssd1306_display_text(handle, 1, line, false));

  int length = snprintf(line, sizeof(line), "T:%.1fC", (double)data->temperature);
  display_large_line(handle, 2, line, length);

  length = snprintf(line, sizeof(line), "H:%.0f%%", (double)data->humidity);
  display_large_line(handle, 4, line, length);
}
