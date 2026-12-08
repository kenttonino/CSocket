#include <stdio.h>
#include <stdint.h>
#include "../../utils/utils.h"

void log_info(char* message) {
  printf("%s[ info ]%s %s", BLUE, RESET, message);
}
