#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../../utils/utils.h"

void chat(int client_file_descriptor) {
  static char client_message[1024];
  static char server_message[1024];

  for (;;) {
    // Send an input to server.
    printf("(Me): ");
    fgets(client_message, sizeof(char) * 1024, stdin);
    send(client_file_descriptor, client_message, strlen(client_message), 0);

    // Read the input from server.
    read(client_file_descriptor, server_message, sizeof(char) * 1024);
    printf("Server: %s", server_message);
    add_new_line(1);
  }
}
