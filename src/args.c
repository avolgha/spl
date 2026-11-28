#include "args.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int parse_args(args_t *args, int argc, char **argv) {
  for (int i = 1; i < argc; i++) {
    char *arg = argv[i];
    if (strlen(arg) > 2 && arg[0] == '-' && arg[1] == '-') {
      if (strcmp(arg, "--help") == 0) {
        printf("\nusage: %s [OPTIONS] <SRC>\n", argv[0]);
        printf("\tSRC: math input of the program in postfix notation which you "
               "want to interpret.\n");
        printf("\tOPTIONS:\n");
        printf("\t\t--dump-stack\twhen the program crashes, print all elements "
               "which are currently on the internal stack.\n");
        printf("\t\t--verbose\tprint verbose output (currently: output result "
               "of every calculation).\n\n");
        exit(0);
      } else if (strcmp(arg, "--dump-stack") == 0) {
        args->dumpStack = true;
      } else if (strcmp(arg, "--verbose") == 0) {
        args->verbose = true;
      } else {
        printf("error: unknown flag \"%s\". use --help for usage.\n", arg);
        return 1;
      }
    } else if (!args->src) {
      args->src = arg;
    } else {
      printf("error: unknown argument \"%s\". use --help for usage.\n", arg);
      return 1;
    }
  }

  if (!args->src) {
    printf("usage: %s [OPTIONS] <SRC>\n", argv[0]);
    return 1;
  }

  return 0;
}
