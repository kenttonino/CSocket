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
  } else {
    // 0 -> Success
    // -1 -> Failed
    printf("Connection Status: %d\n", status);
  }

  char* client_input = malloc(sizeof(char) * 1024);
  for (;;) {
    // Send an input to the server.
    printf("(Me): ");
    fgets(client_input, sizeof(client_input), stdin);
    send(client_file_descriptor, client_input, strlen(client_input), 0);

    // Reset the client_input variable.
    read(client_file_descriptor, client_input, sizeof(client_input) - 1);
    printf("(Server): %s \n", client_input);
  }


  // Close the client connection to server, and free all memories.
  close(client_file_descriptor);
  free(client_input);
  return 0;
}
