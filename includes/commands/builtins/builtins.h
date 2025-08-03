#pragma once

int lsh_cd(char **);
int lsh_help(char **);
int lsh_exit(char **);
int lsh_num_builtin();

extern char * builtin_str[];
extern int (*builtin_func[])(char **);
