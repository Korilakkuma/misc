#include <stdio.h>
#include <stdlib.h>

#include "shell.h"

void shell(void) {
  char buf[1024];

  fputs(" > ", stdout);
  fgets(buf, sizeof(buf), stdin);

  char **command_list = lex(buf);

  parse(command_list);

  free(command_list);
}
