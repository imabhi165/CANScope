#include <stdio.h>

#include <zlog.h>

#include "../include/can_capture.h"

int main(int argc, char *argv[]) {
  const char *interface_name = "vcan0";

  if (argc > 1) {
    interface_name = argv[1];
  }

  /* Initialize logging */
  if (zlog_init("configs/zlog.conf")) {
    fprintf(stderr, "Failed to initialize zlog\n");
    return 1;
  }

  /* Get application logger */
  zlog_category_t *logger = zlog_get_category("canscope");

  if (logger == NULL) {
    fprintf(stderr, "Failed to create zlog category\n");
    zlog_fini();
    return 1;
  }

  zlog_info(logger, "CANScope Capture Agent starting");
  zlog_info(logger, "CAN interface: %s", interface_name);

  int result = can_capture_start(interface_name);

  zlog_info(logger, "CANScope Capture Agent shutting down");

  /* Cleanup */
  zlog_fini();

  return result;
}
