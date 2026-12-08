#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "../../utils/utils.h"

void chat(int client_file_descriptor) {
  char* client_message = malloc(sizeof(char) * 1024);
  char* server_message = malloc(sizeof(char) * 1024);

  for (;;) {
    // Read the message of TCP client.
    read(client_file_descriptor, client_message, sizeof(char) * 1024);
    printf("Client: %s", client_message);

    // Get input message of server.
    printf("(Me): ");
    fgets(server_message, sizeof(char) * 1024, stdin);
    add_new_line(1);

    // Write the server message to the client.
    write(client_file_descriptor, server_message, sizeof(char) * 1024);

    // Reset the messages.
    memset(client_message, 0, sizeof(char) * 1024);
    memset(server_message, 0, sizeof(char) * 1024);
  }

  free(client_message);
  free(server_message);
}
