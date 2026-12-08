#include <stdio.h>
#include <strings.h>
#include <string.h>
#include <unistd.h>
#include "../../utils/utils.h"

void chat(int client_file_descriptor) {
  char max_buffer[MAX_BUFFER];
  int num_char;
  ssize_t value_read;
  char buffer[1024] = { 0 };

  for (;;) {

    // Read the message of TCP client.
    value_read = read(client_file_descriptor, buffer, 1024 - 1);
    buffer[value_read] = '\0';
    printf("Client: %s\n", buffer);

    bzero(max_buffer, sizeof(max_buffer));
    printf("(Me): ");
    num_char = 0;

    // Read each character in stdin and stop when its a newline.
    while ((max_buffer[num_char++] = getchar()) != '\n');

    write(client_file_descriptor, max_buffer, sizeof(max_buffer) - 1);
    bzero(max_buffer, sizeof(max_buffer));
    read(client_file_descriptor, max_buffer, sizeof(max_buffer) - 1);
    printf("From Server: %s", max_buffer);

    if ((strncmp(max_buffer, "exit", 4)) == 0) {
      printf("Client Exit. \n");
      break;
    }
  }
}
