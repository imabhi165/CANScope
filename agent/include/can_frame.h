
#ifndef CAN_FRAME_H
#define CAN_FRAME_H

#include <linux/can.h>
#include <time.h>

/*
 * Print a received CAN frame.
 *
 * frame:
 *     Pointer to the received CAN frame.
 *
 * timestamp:
 *     Timestamp associated with the received frame.
 *
 * is_kernel_timestamp:
 *     1 if timestamp came from kernel ancillary data.
 *     0 if it is a userspace fallback timestamp.
 */
void can_frame_print(const struct can_frame *frame,
                     const struct timespec *timestamp, int is_kernel_timestamp);

#endif
