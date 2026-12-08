#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include "./socket/socket.h"
#include "./utils/utils.h"
#include "./chat/chat.h"

int main() {
  int server_file_descriptor;
  int client_file_descriptor;
  ssize_t value_read;
  socklen_t socket_length;
  char buffer[1024] = { 0 };
  SocketAddressV4 server_address;
  SocketAddressV4 client_address;

  // Socket creation.
  server_file_descriptor = socket_creation();

  // Assign the IP & Port.
  socket_server_binding(server_file_descriptor, server_address);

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
      printf("Server listening at port %d. \n", internet_socket_address.sin_port);
    }
  }

  // Accept data packet from clients.
  client_file_descriptor = accept(server_file_descriptor, (SocketAddress*)&client_address, &socket_length);
  if (client_file_descriptor < 0) {
    printf("Server accept failed. \n");
    exit(0);
  } else {
    printf("Client File Descriptor: %d\n", client_file_descriptor);
    printf("Server accept client connection.\n");
  }

  // Read the message of TCP client.
  value_read = read(client_file_descriptor, buffer, 1024 - 1);
  buffer[value_read] = '\0';
  printf("From CLient: %s\n", buffer);

  // Sent message to the client.
  chat(client_file_descriptor);

  close(server_file_descriptor);
  close(server_file_descriptor);

  return 0;
}
