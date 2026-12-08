#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include "./socket/socket.h"
#include "../utils/utils.h"
#include "./chat/chat.h"
#include "./display/display.h"

int main() {
  system("clear");
  add_new_line(1);
  log_description();
  add_new_line(2);

  int server_file_descriptor;
  int client_file_descriptor;
  SocketAddressV4 server_address;
  SocketAddressV4 client_address;

  // Socket creation.
  server_file_descriptor = socket_creation();
  add_new_line(1);

  // Assign the IP & Port.
  socket_server_binding(server_file_descriptor, server_address);
  add_new_line(1);

  // Server ready to listen.
  int listen_check = listen(server_file_descriptor, 3);
  if (listen_check != 0) {
    printf("Server listen failed. \n");
    exit(0);
  } else {
    SocketAddressV4 internet_socket_address;
    socklen_t internet_socket_address_len = sizeof(internet_socket_address);

    if (getsockname(server_file_descriptor, (struct sockaddr*)&internet_socket_address, &internet_socket_address_len)) {
      perror("getsockname");
    } else {
      static char port_message[1000];
      sprintf(port_message, "Server is listening at port %d", internet_socket_address.sin_port);
      log_info(port_message);
      add_new_line(1);
    }
  }

  // Accept data packet from clients.
  socklen_t socket_length = sizeof(client_address);
  client_file_descriptor = accept(server_file_descriptor, (SocketAddress*)&client_address, &socket_length);
  if (client_file_descriptor < 0) {
    printf("Server accept failed.");
    add_new_line(1);
    exit(0);
  } else {
    printf("Client File Descriptor: %d", client_file_descriptor);
    add_new_line(1);
    printf("Server accept client connection.");
    add_new_line(2);
  }


  // Sent message to the client.
  chat(client_file_descriptor);

  // Close all file descriptor.
  close(server_file_descriptor);
  close(client_file_descriptor);

  return 0;
}
