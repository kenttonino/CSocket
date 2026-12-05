#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include "./socket/socket.h"
#include "./utils/utils.h"
#include "./chat/chat.h"

int main() {
  int socket_file_descriptor;
  int connection_file_descriptor;
  ssize_t value_read;
  socklen_t socket_length;
  char buffer[1024] = { 0 };
  char* hello = "Hello from server";
  SocketAddressV4 server_address;
  SocketAddressV4 cli;

  // Socket creation.
  socket_file_descriptor = socket_creation();

  // Assign the IP & Port.
  socket_server_binding(socket_file_descriptor, server_address);

  // Server ready to listen.
  int listen_check = listen(socket_file_descriptor, 3);
  if (listen_check != 0) {
    printf("Server listen failed. \n");
    exit(0);
  } else {
    struct sockaddr_in internet_socket_address;
    socklen_t internet_socket_address_len = sizeof(internet_socket_address);

    if (getsockname(socket_file_descriptor, (struct sockaddr*)&internet_socket_address, &internet_socket_address_len)) {
      perror("getsockname");
    } else {
      printf("Server listening at port %d. \n", internet_socket_address.sin_port);
    }
  }

  // Accept data packet from clients.
  socket_length = sizeof(cli);
  connection_file_descriptor = accept(socket_file_descriptor, (SocketAddress*)&cli, &socket_length);
  if (connection_file_descriptor < 0) {
    printf("Server accept failed. \n");
    exit(0);
  } else {
    printf("Server accept client connection.\n");
  }

  chat(connection_file_descriptor);
  value_read = read(connection_file_descriptor, buffer, 1024 - 1);
  buffer[value_read] = '\0';
  send(connection_file_descriptor, hello, strlen(hello), 0);
  close(connection_file_descriptor);
  close(socket_file_descriptor);

  return 0;
}
