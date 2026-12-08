#include <stdio.h>
#include "../../utils/utils.h"

void display_description(void) {
  printf("%s# ------------ #%s", BLUE, RESET);
  add_new_line(1);
  printf("%s#              #%s", BLUE, RESET);
  add_new_line(1);
  printf("%s#%s    %sSERVER%s    %s#%s", BLUE, RESET, GREEN, RESET, BLUE, RESET);
  add_new_line(1);
  printf("%s#              #%s", BLUE, RESET);
  add_new_line(1);
  printf("%s# ------------ #%s", BLUE, RESET);
}
