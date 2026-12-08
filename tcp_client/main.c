#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include "../utils/utils.h"

int main() {
  int status;
  int client_file_descriptor;
  SocketAddressV4 server_address;

  if ((client_file_descriptor = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    printf("Socket creation error.");
    return -1;
  }

  server_address.sin_family = AF_INET;
  server_address.sin_port = PORT;

  if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
    printf("Address not supported.");
    return -1;
  }

  status = connect(client_file_descriptor, (SocketAddress*)&server_address, sizeof(server_address));
  if (status < 0) {
    printf("Connection failed.");
    return -1;
  } else {
    // 0 -> Success
    // -1 -> Failed
    printf("Client successfully connect to server: %d", status);
    add_new_line(2);
  }

  char* client_message = malloc(sizeof(char) * 1024);
  char* server_message = malloc(sizeof(char) * 1024);
  for (;;) {
    // Send an input to the server.
    printf("(Me): ");
    fgets(client_message, sizeof(char) * 1024, stdin);
    send(client_file_descriptor, client_message, strlen(client_message), 0);

    // Reset the client_input variable.
    read(client_file_descriptor, server_message, sizeof(char) * 1024);
    printf("Server: %s", server_message);
    add_new_line(1);
  }


  // Close the client connection to server, and free all memories.
  free(client_message);
  free(server_message);
  close(client_file_descriptor);
  return 0;
}
