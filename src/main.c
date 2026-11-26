#include "display.h"

void app_main(void) {
  display_handle_t display;
  display_init(&display);
  display_show_text(display, "Hello world!");
}