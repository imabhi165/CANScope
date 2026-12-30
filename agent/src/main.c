
#include <stdio.h>

#include "../include/can_capture.h"

int main(int argc, char *argv[]) {
  const char *interface_name = "vcan0";

  if (argc > 1) {
    interface_name = argv[1];
  }

  return can_capture_start(interface_name);
}
