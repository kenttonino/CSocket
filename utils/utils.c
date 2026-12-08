#include <stdio.h>
#include "./ansi_color.h"

void add_new_line(int num_lines) {
  for (int i = 0; i < num_lines; i++) {
    printf("\n");
  }
}

void text_info(char* text) {
  printf("%sinfo ->%s %s", BLUE, RESET, text);
}
