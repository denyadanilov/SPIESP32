#include "display.h"

#include "esp_err.h"
#define CLK_PIN 17
#define DATA_PIN 16

static i2c_master_bus_handle_t i2c_handle;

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