
#include "commands/builtins/builtins.h"
#include "functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define LSH_BUFFER_SIZE 1024
#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"

extern char* working_directory;

void lsh_loop(void) {
  char *line;
  char **args;
  int status;
  
  do {
    printf("\n%s$ ",working_directory);
    line = lsh_read_line();
    args = lsh_split_line(line);
    status = lsh_execute(args);

    free(line);
    free(args);
  } while (status);
}

// function to read line
char *lsh_read_line(void) {
  int bufsize = LSH_BUFFER_SIZE;
  int position = 0;
  char *buffer = malloc(sizeof(char) * bufsize);
  int c;

  if (!buffer) {
    fprintf(stderr, "lsh: unable to allocate memory \n");
    exit(EXIT_FAILURE);
  }
  while (1) {
    c = getchar();
    if (c == EOF || c == '\n') {
      buffer[position] = '\0';
      return buffer;
    } else {
      buffer[position] = c;
    }
    position++;

    // error:handling
    //  if we exceed the buffer then we wil reallocate
    if (position >= bufsize) {
      bufsize += LSH_BUFFER_SIZE;
      buffer = realloc(buffer, bufsize);
      if (!buffer) {
        fprintf(stderr, "lsh: unable to reallocate memory");
        exit(EXIT_FAILURE);
      }
    }
  }
}

char **lsh_split_line(char *line) {
  int buffsize = LSH_TOK_BUFSIZE, position = 0;
  char **tokens = malloc(buffsize * sizeof(char *));
  char *token;

  if (!tokens) {
    fprintf(stderr, "lsh: unable to allocate memory for tokens");
    exit(EXIT_FAILURE);
  }

  token = strtok(line, LSH_TOK_DELIM);
  while (token != NULL) {
    tokens[position] = token;
    position++;

    if (position >= buffsize) {
      buffsize += LSH_TOK_BUFSIZE;
      tokens = realloc(tokens, buffsize * sizeof(char *));
      if (!tokens) {
        fprintf(stderr, "lsh:unable to reallocate memory for tokens");
        exit(EXIT_FAILURE);
      }
    }
    token = strtok(NULL, LSH_TOK_DELIM);
  }
  tokens[position] = NULL;
  return tokens;
}

int lsh_execute(char **args) {
  int i;
  if (args[0] == NULL) {
    return 1;
  }
  for (i = 0; i < lsh_num_builtin(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (builtin_func[i])(args);
    }
  }
  fprintf(stderr, "lsh: given command not found ");
  return 1;
}

int lsh_launch(char **args) {
  pid_t pid, wpid;
  int status;
  pid = fork();
  if (pid == 0) {
    if (execvp(args[0], args) == -1) {
      perror("lsh");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    perror("lsh");
  } else {
    do {
      wpid = waitpid(pid, &status, WUNTRACED);

    } while (!WIFEXITED(status) && WIFSIGNALED(status));
  }
  return 1;
}
