#include <stdio.h>
#include "./ansi_color.h"

void log_info(char* message) {
  printf("%s[ info ]%s %s", BLUE, RESET, message);
}

void log_error(char* message) {
  printf("%s[ error ]%s %s", RED, RESET, message);
}
