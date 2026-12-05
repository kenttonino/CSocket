#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <errno.h>
#include "../utils/utils.h"

int main() {
  int status;
  int value_read;
  int client_file_descriptor;
  SocketAddressV4 server_address;
  char* hello = "Hello from Client!";
  char buffer[1024] = {0};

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

  send(client_file_descriptor, hello, strlen(hello), 0);
  printf("Hello message sent.\n");
  value_read = read(client_file_descriptor, buffer, 1024 - 1);
  printf("value_read, %d, errno: %s\n", value_read, strerror(errno));
  buffer[value_read] = '\0';
  printf("%s\n", buffer);

  close(client_file_descriptor);
  return 0;
}
