
#ifndef CAN_CAPTURE_H
#define CAN_CAPTURE_H

/*
 * Public interface of the CAN capture module.
 * Other source files can use these functions
 * by including this header.
 */

int can_capture_start(const char *interface_name);

#endif
