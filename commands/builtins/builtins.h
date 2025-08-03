

int lsh_cd(char **);
int lsh_help(char **);
int lsh_exit(char **);


char *builtin_str[] ={
  "cd",
  "help",
  "exit"
};

int (*builtin_func[])(char **) = {
  &lsh_cd,
  &lsh_help,
  &lsh_exit 
};

