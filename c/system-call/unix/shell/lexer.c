#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *compact(char *s);
static char *trim(char *s);

char **lex(char *command_string) {
  char *p;

  int ch;

  if ((p = strchr(command_string, '\n')) == NULL) {
    while ((ch = fgetc(stdin)) != EOF) {
      if (ch == '\n') {
        break;
      }
    }
  } else {
    *p = '\0';
  }

  char *command = (char *)malloc(sizeof(command_string));

  strcpy(command, trim(compact(command_string)));

  char **args = (char **)malloc((256 * 256) * sizeof(char));

  int argc = 0;

  while (*command != '\0') {
    if ((p = strchr(command, ' ')) == NULL) {
      args[argc++] = command;

      args[argc] = NULL;

      break;
    }

    *p = '\0';

    args[argc] = (char *)malloc(strlen(command) * sizeof(char));

    strcpy(args[argc], command);

    command = (p + 1);

    ++argc;
  }

  return args;
}

static char *compact(char *s) {
  char *new_string = (char *)malloc((strlen(s) + 1) * sizeof(char));

  int p = 0;

  int has_space = 0;

  while (*s != '\0') {
    if (isspace(*s)) {
      new_string[p] = ' ';

      has_space = 1;
    } else {
      if (has_space) {
        ++p;
      }

      new_string[p++] = *s;

      has_space = 0;
    }

    ++s;
  }

  new_string[p] = '\0';

  return new_string;
}

static char *trim(char *s) {
  if ((s == NULL) || (*s == '\0')) {
    return s;
  }

  size_t len = strlen(s);

  while (len > 0) {
    if (!isspace(s[len - 1])) {
      break;
    }

    --len;
  }

  s[len] = '\0';

  while (isspace(*s)) {
    ++s;
  }

  return s;
}
