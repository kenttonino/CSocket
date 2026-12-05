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
    printf("\n Socket creation error. \n");
    return -1;
  }

  server_address.sin_family = AF_INET;
  server_address.sin_port = PORT;

  if (inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr) <= 0) {
    printf("\nAddress not supported.");
    return -1;
  }

  status = connect(client_file_descriptor, (SocketAddress*)&server_address, sizeof(server_address));
  if (status < 0) {
    printf("\nConnection failed.\n");
    return -1;
  }

  // Send an input to the server.
  char* client_input = malloc(sizeof(char) * 1024);
  printf("To Server: ");
  scanf("%s", client_input);
  send(client_file_descriptor, client_input, strlen(client_input), 0);

  // Close the client connection to server, and free all memories.
  close(client_file_descriptor);
  free(client_input);
  return 0;
}
