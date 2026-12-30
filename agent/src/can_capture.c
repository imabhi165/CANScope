#define _DEFAULT_SOURCE
#include "../include/can_capture.h"

#define _DEFAULT_SOURCE

#include "../include/can_frame.h"

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <sys/ioctl.h>
#include <sys/socket.h>

#include <linux/can.h>
#include <linux/can/raw.h>

#include <net/if.h>

static volatile sig_atomic_t stop_requested = 0;

static void handle_signal(int signal_number) {
  (void)signal_number;

  stop_requested = 1;
}

int can_capture_start(const char *interface_name) {
  int sock_fd;

  struct sockaddr_can addr;
  struct ifreq ifr;

  struct sigaction sa = {0};

  int enable_timestamp = 1;

  /*
   * STEP 1: Register signal handlers.
   */

  sa.sa_handler = handle_signal;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;

  if (sigaction(SIGINT, &sa, NULL) == -1 ||
      sigaction(SIGTERM, &sa, NULL) == -1) {
    perror("sigaction");
    return -1;
  }

  /*
   * STEP 2: Create CAN raw socket.
   */

  sock_fd = socket(PF_CAN, SOCK_RAW, CAN_RAW);

  if (sock_fd < 0) {
    perror("socket");
    return -1;
  }

  /*
   * STEP 3: Enable kernel timestamps.
   */

  if (setsockopt(sock_fd, SOL_SOCKET, SO_TIMESTAMPNS, &enable_timestamp,
                 sizeof(enable_timestamp)) < 0) {
    perror("setsockopt SO_TIMESTAMPNS");
    close(sock_fd);
    return -1;
  }

  /*
   * STEP 4: Resolve CAN interface index.
   */

  memset(&ifr, 0, sizeof(ifr));

  snprintf(ifr.ifr_name, sizeof(ifr.ifr_name), "%s", interface_name);

  if (ioctl(sock_fd, SIOCGIFINDEX, &ifr) < 0) {
    perror("ioctl SIOCGIFINDEX");
    close(sock_fd);
    return -1;
  }

  /*
   * STEP 5: Prepare CAN socket address.
   */

  memset(&addr, 0, sizeof(addr));

  addr.can_family = AF_CAN;
  addr.can_ifindex = ifr.ifr_ifindex;

  /*
   * STEP 6: Bind socket.
   */

  if (bind(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    close(sock_fd);
    return -1;
  }

  printf("=================================\n");
  printf("      CANScope Capture Agent     \n");
  printf("=================================\n");

  printf("Interface : %s\n", interface_name);
  printf("Index     : %d\n", ifr.ifr_ifindex);
  printf("Timestamp : Kernel SO_TIMESTAMPNS\n");
  printf("Status    : Listening\n\n");

  /*
   * STEP 7: Receive CAN frames.
   */

  while (!stop_requested) {
    struct can_frame frame;

    struct timespec timestamp = {0};

    int is_kernel_timestamp = 0;

    struct iovec iov = {.iov_base = &frame, .iov_len = sizeof(frame)};

    /*
     * Union provides suitable alignment for cmsghdr.
     */
    union {
      struct cmsghdr alignment;
      char buffer[CMSG_SPACE(sizeof(struct timespec))];
    } control;

    struct msghdr msg = {0};

    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;

    msg.msg_control = control.buffer;
    msg.msg_controllen = sizeof(control.buffer);

    /*
     * Receive frame and ancillary data.
     */

    ssize_t bytes_read = recvmsg(sock_fd, &msg, 0);

    if (bytes_read < 0) {
      if (errno == EINTR) {
        if (stop_requested) {
          break;
        }

        continue;
      }

      perror("recvmsg");
      close(sock_fd);
      return -1;
    }

    if ((size_t)bytes_read != sizeof(frame) || (msg.msg_flags & MSG_TRUNC)) {
      fprintf(stderr, "Invalid or truncated CAN frame\n");
      continue;
    }

    /*
     * STEP 8: Extract kernel timestamp.
     */

    for (struct cmsghdr *cmsg = CMSG_FIRSTHDR(&msg); cmsg != NULL;
         cmsg = CMSG_NXTHDR(&msg, cmsg)) {
      if (cmsg->cmsg_level == SOL_SOCKET &&
          cmsg->cmsg_type == SCM_TIMESTAMPNS &&
          cmsg->cmsg_len >= CMSG_LEN(sizeof(timestamp))) {
        memcpy(&timestamp, CMSG_DATA(cmsg), sizeof(timestamp));

        is_kernel_timestamp = 1;

        break;
      }
    }

    /*
     * STEP 9: Fallback if timestamp is missing.
     */

    if (!is_kernel_timestamp) {
      if (clock_gettime(CLOCK_REALTIME, &timestamp) < 0) {
        perror("clock_gettime");
        continue;
      }
    }

    /*
     * STEP 10: Delegate frame presentation.
     */

    can_frame_print(&frame, &timestamp, is_kernel_timestamp);
  }

  /*
   * STEP 11: Cleanup.
   */

  printf("\nShutdown requested.\n");

  close(sock_fd);

  printf("CAN socket closed.\n");
  printf("CANScope Capture Agent stopped.\n");

  return 0;
}
