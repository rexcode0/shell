#pragma once
#include <stdio.h>
#include <stdlib.h>

 
void lsh_loop(void);

char *lsh_read_line(void);

char *lsh_read_line(void);

char **lsh_split_line(char *line);

int lsh_execute(char**);
int lsh_launch(char**);

