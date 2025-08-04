
#include "builtins.h" 
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char *builtin_str[] ={
  "cd",
  "help",
  "exit",
  "clear"
};

int (*builtin_func[])(char **) = {
  &lsh_cd,
  &lsh_help,
  &lsh_exit,
  &lsh_clear 
};

int lsh_num_builtin(){
  return sizeof(builtin_str)/sizeof(char*);
}

int lsh_cd(char **args){
  if(args[1]==NULL)
  {
    fprintf(stderr, "lsh: no arguments given");
  } else {
    if(chdir(args[1])!=0){
      perror("lsh");
    }
    
  }
return 1;  
}

int lsh_help(char **args)
{
  int i;
  printf("interesting shell \n");
  printf("hmm.. just give me the names of programs and hit enter , i will execute them\n");
  printf("given are bulitins that i have made \n");
  for(i=0 ;i<lsh_num_builtin();i++)
  {
    printf("%s\n",builtin_str[i]);
  }
  printf("for rest of the commands ");
  sleep(2);
  printf("there are no more commands \n");

  return 1;
}

int lsh_clear(char **args)
{
  printf("\e[H\e[2J");
  return 1;
}
int lsh_exit(char **args)
{
  return 0;
}



