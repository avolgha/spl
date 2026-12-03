#include <stdio.h>

#include "args.h"
#include "expression.h"
#include "stack.h"

int main(int argc, char **argv) {
  args_t args = {.src = NULL, .dumpStack = false};
  if (parse_args(&args, argc, argv) != 0) {
    return 1;
  }

  registry_t registry = {1.0};

  stack_t stack = {.items = {0}, .length = 0};
  size_t i = 0;
  int parse_result = parse_expression(&args, &stack, &registry, args.src, &i);
  if (parse_result < 0) {
    if (args.dumpStack)
      stack_dump(&stack);
    return -parse_result;
  }

  if (parse_result > 0) {
    printf("error: unknown error occurred in expression parser. got return "
           "code %d.\n",
           parse_result);
    if (args.dumpStack)
      stack_dump(&stack);
    return parse_result;
  }

  if (stack.length > 1) {
    printf("error: all items on the stack need to be used. %zu remaining.\n",
           stack.length);
    if (args.dumpStack)
      stack_dump(&stack);
    return 1;
  }

  if (stack.length == 0) {
    printf("error: no items were added to the stack.\n");
    return 1;
  }

  printf("result: %Lf\n", stack.items[0]);
  return 0;
}
