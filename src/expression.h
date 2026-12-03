#pragma once
#include "args.h"
#include "stack.h"

typedef stack_item_t registry_t[64];

int parse_expression(args_t *args, stack_t *dest, registry_t *registry,
                     char src[], size_t *i);
