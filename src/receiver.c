#include "receiver.h"

#include <string.h>

#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"

#define SPI_MOSI_PIN 41
#define SPI_CLK_PIN 40
#define SPI_CS_PIN 38

void receiver_init(receiver_handle_t* handle) {
  ESP_ERROR_CHECK(handle != NULL ? ESP_OK : ESP_ERR_INVALID_ARG);

  const spi_bus_config_t bus_config = {
      .mosi_io_num = SPI_MOSI_PIN,
      .miso_io_num = -1,
      .sclk_io_num = SPI_CLK_PIN,
      .quadwp_io_num = -1,
      .quadhd_io_num = -1,
  };
  const spi_slave_interface_config_t slave_config = {
      .mode = 0,
      .spics_io_num = SPI_CS_PIN,
      .queue_size = 1,
      .flags = 0,
  };

  handle->host = SPI2_HOST;
  ESP_ERROR_CHECK(spi_slave_initialize(handle->host, &bus_config, &slave_config,
                                       SPI_DMA_CH_AUTO));
}

size_t receiver_receive(receiver_handle_t* handle, uint8_t* buffer,
                        size_t size) {
  // DMA buffers must be word aligned and a multiple of 4 bytes
  static WORD_ALIGNED_ATTR uint8_t rx_buffer[RECEIVER_BUFFER_SIZE];

  if (handle == NULL || buffer == NULL || size > sizeof(rx_buffer)) {
    return 0;
  }

  memset(rx_buffer, 0, sizeof(rx_buffer));
  spi_slave_transaction_t transaction = {
      .length = sizeof(rx_buffer) * 8,
      .rx_buffer = rx_buffer,
  };
  ESP_ERROR_CHECK(
      spi_slave_transmit(handle->host, &transaction, portMAX_DELAY));

  size_t received = transaction.trans_len / 8;
  if (received > size) {
    received = size;
  }
  memcpy(buffer, rx_buffer, received);
  return received;
}
