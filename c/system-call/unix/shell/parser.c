#include <stdlib.h>
#include <string.h>

void parse(char **command_list) {
  while (*command_list != NULL) {
    ++command_list;

    if (strncmp(*command_list, "if", 2) == 0) {
    }

    if (strncmp(*command_list, "then", 4) == 0) {
    }
  }
}
