#pragma once
#include "args.h"
#include "stack.h"

int parse_expression(args_t *args, stack_t *dest, char src[], size_t *i);
