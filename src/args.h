#pragma once
#include <stdbool.h>

typedef struct {
  char *src;
  bool dumpStack;
  bool verbose;
} args_t;

int parse_args(args_t *args, int argc, char **argv);
