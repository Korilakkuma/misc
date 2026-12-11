#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char *trim(char *s);

int main(void) {
  while (1) {
    pid_t child_process_id = fork();

    if (child_process_id == -1) {
      perror("fork");
      exit(EXIT_FAILURE);
    }

    if (child_process_id == 0) {
      char buf[1024];

      fputs(" > ", stdout);
      fgets(buf, sizeof(buf), stdin);

      char *p;

      int ch;

      if ((p = strchr(buf, '\n')) == NULL) {
        while ((ch = fgetc(stdin)) != EOF) {
          if (ch == '\n') {
            break;
          }
        }
      } else {
        *p = '\0';
      }

      char *command = (char *)malloc(sizeof(buf));

      strcpy(command, trim(buf));

      printf("command is %s\n", command);

      char *args[256];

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

      execvp(args[0], args);
      perror("execvp");
    } else {
      int status;

      if (wait(&status) == -1) {
        perror("wait");
        exit(EXIT_FAILURE);
      }

      /*
      if (WIFEXITED(status)) {
        int sig = WEXITSTATUS(status);
      }

      if (WIFSIGNALED(status)) {
        int sig = WTERMSIG(status);
      }
      */
    }
  }

  return 0;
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
