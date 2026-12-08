#include <stdlib.h>
#include <sys/socket.h>
#include "../../utils/utils.h"

int socket_creation(void) {
  int socket_file_descriptor;

  // AF_INET = IPv4 Internet protocl.
  // Sequenced, reliable, connection-based byte streams.
  // 0 = No protocol is specified, choose automatically.
  socket_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_file_descriptor == -1) {
    log_error("Socket failed creation.");
    add_new_line(1);
    exit(1);
  } else {
    log_info("Socket created successfully.");
  }

  return socket_file_descriptor;
}
