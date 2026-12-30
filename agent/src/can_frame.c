
#include "../include/can_frame.h"

#include <linux/can.h>
#include <stdio.h>

static void print_can_id(canid_t can_id) {
  if (can_id & CAN_ERR_FLAG) {
    printf("Frame Type : Error\n");
    printf("CAN ID     : 0x%X\n", can_id & CAN_ERR_MASK);
  } else if (can_id & CAN_EFF_FLAG) {
    printf("Frame Type : Extended\n");
    printf("CAN ID     : 0x%X\n", can_id & CAN_EFF_MASK);
  } else {
    printf("Frame Type : Standard\n");
    printf("CAN ID     : 0x%X\n", can_id & CAN_SFF_MASK);
  }
}

static void print_payload(const struct can_frame *frame) {
  if (frame->can_id & CAN_RTR_FLAG) {
    printf("RTR        : Yes\n");
    return;
  }

  printf("RTR        : No\n");
  printf("DLC        : %u\n", frame->len);

  printf("Payload    : ");

  for (unsigned int i = 0; i < frame->len; i++) {
    printf("%02X ", frame->data[i]);
  }

  printf("\n");
}

static void print_frame_timestamp(const struct timespec *timestamp,
                                  int is_kernel_timestamp) {
  if (timestamp == NULL) {
    printf("Timestamp  : Unavailable\n");
    return;
  }

  printf("Timestamp  : %lld.%09ld\n", (long long)timestamp->tv_sec,
         timestamp->tv_nsec);

  printf("Timestamp source: %s\n",
         is_kernel_timestamp ? "Kernel" : "Userspace fallback");
}

void can_frame_print(const struct can_frame *frame,
                     const struct timespec *timestamp,
                     int is_kernel_timestamp) {
  if (frame == NULL) {
    fprintf(stderr, "Invalid CAN frame pointer\n");
    return;
  }

  printf("\n========== CAN FRAME ==========\n");

  print_frame_timestamp(timestamp, is_kernel_timestamp);

  print_can_id(frame->can_id);

  print_payload(frame);

  printf("===============================\n");

  fflush(stdout);
}
