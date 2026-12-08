#include <stdio.h>
#include "./ansi_color.h"

void add_new_line(int num_lines) {
  for (int i = 0; i < num_lines; i++) {
    printf("\n");
  }
}

void log_info(char* message) {
  printf("%s[ info ]%s %s", BLUE, RESET, message);
}
