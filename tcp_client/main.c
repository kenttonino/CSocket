#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include "../utils/utils.h"
#include "./display/display.h"
#include "./chat/chat.h"

int main() {
  system("clear");
  add_new_line(1);
  display_description();
  add_new_line(2);

  int status;
  int client_file_descriptor;
  SocketAddressV4 server_address;

  if ((client_file_descriptor = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    log_error("Failed to create socket.");
    add_new_line(1);
    return -1;
  }

  server_address.sin_family = AF_INET;
  server_address.sin_port = PORT;

  if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
    log_error("Address not supported");
    add_new_line(1);
    return -1;
  }

  status = connect(client_file_descriptor, (SocketAddress*)&server_address, sizeof(server_address));
  if (status < 0) {
    log_error("Client failed to connect to server.");
    add_new_line(1);
    return -1;
  } else {
    log_info("Client successfully connected to server.");
    add_new_line(2);
  }

  // Chat with server.
  chat(client_file_descriptor);

  // Close the client connection to server, and free all memories.
  close(client_file_descriptor);

  return 0;
}
