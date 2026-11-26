#include "climate_station_data.h"
#include "display.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "receiver.h"

static const char* TAG = "main";

static void weather_task(void* arg) {
  display_handle_t display;
  receiver_handle_t receiver;
  display_init(&display);
  receiver_init(&receiver);
  display_show_text(display, "Waiting for data");

  climate_station_data_t data;
  for (;;) {
    size_t received =
        receiver_receive(&receiver, (uint8_t*)&data, sizeof(data));
    if (received != sizeof(data)) {
      ESP_LOGW(TAG, "Unexpected SPI frame size: %u", (unsigned)received);
      continue;
    }

    display_show_climate(display, &data);
  }
}

void app_main(void) {
  xTaskCreate(weather_task, "weather", 4096, NULL, 5, NULL);
}
