#ifndef RECEIVER_H
#define RECEIVER_H

#include "driver/spi_slave.h"

#define RECEIVER_BUFFER_SIZE 64

typedef struct {
  spi_host_device_t host;
} receiver_handle_t;

void receiver_init(receiver_handle_t* handle);

// Blocks until the master completes a transaction; returns bytes received.
size_t receiver_receive(receiver_handle_t* handle, uint8_t* buffer, size_t size);

#endif
