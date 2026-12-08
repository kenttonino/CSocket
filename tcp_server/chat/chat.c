#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include "../../utils/utils.h"

void chat(int client_file_descriptor) {
  static char client_message[1024];
  static char server_message[1024];

  for (;;) {
    // Read the message of from client.
    read(client_file_descriptor, client_message, sizeof(char) * 1024);

    // Force exit if client side hit Ctrl + C or close the terminal.
    if (client_message[strlen(client_message) - 1] != '\n') {
      log_error("Client disconnected.");
      add_new_line(1);
      exit(1);
    }

    // Show client message.
    printf("Client: %s", client_message);

    // Get input message from server.
    printf("(Me): ");
    fgets(server_message, sizeof(char) * 1024, stdin);
    add_new_line(1);

    // Write the server message to the client.
    write(client_file_descriptor, server_message, sizeof(char) * 1024);

    // Reset the messages.
    memset(client_message, 0, sizeof(char) * 1024);
    memset(server_message, 0, sizeof(char) * 1024);
  }
}
