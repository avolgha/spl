#include "expression.h"
#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define NUM_BUF_SIZE 128
#define BINOP_FMT(op) "%Lf " op " %Lf = %Lf"
#define UNRY_FN_FMT(fn) fn "(%Lf) = %Lf"

typedef struct {
  char *name;
  char *fmt;
  stack_item_t (*func)(stack_item_t);
} unary_operation_t;

int unary_operation(stack_t *stack, args_t *args,
                    stack_item_t (*func)(stack_item_t), char *op_format) {
  if (stack->length < 1) {
    printf("error: not enough arguments on the stack.\n");
    return -1;
  }
  stack_item_t *one = stack_pop(stack);
  stack_item_t result = func(*one);
  if (args->verbose) {
    printf("calc: ");
    printf(op_format, *one, result);
    printf("\n");
  }
  stack_push(stack, result);
  return 0;
}

int binary_operation(stack_t *stack, args_t *args,
                     stack_item_t (*func)(stack_item_t, stack_item_t),
                     char *op_format) {
  if (stack->length < 2) {
    printf("error: not enough arguments on the stack.\n");
    return -1;
  }
  stack_item_t *two = stack_pop(stack);
  stack_item_t *one = stack_pop(stack);
  stack_item_t result = func(*one, *two);
  if (args->verbose) {
    printf("calc: ");
    printf(op_format, *one, *two, result);
    printf("\n");
  }
  stack_push(stack, result);
  return 0;
}

stack_item_t op_add(stack_item_t a, stack_item_t b) { return a + b; }
stack_item_t op_sub(stack_item_t a, stack_item_t b) { return a - b; }
stack_item_t op_mul(stack_item_t a, stack_item_t b) { return a * b; }
stack_item_t op_div(stack_item_t a, stack_item_t b) { return a / b; }
stack_item_t op_mod(stack_item_t a, stack_item_t b) { return fmod(a, b); }

stack_item_t op_inv(stack_item_t a) { return 1 / a; }
stack_item_t op_abs(stack_item_t a) { return a >= 0 ? a : -a; }

stack_item_t op_fact(stack_item_t a) {
  if (op_mod(a, 1) != 0 || a < 0) {
    printf("error: factorial only works on natural numbers (positive + whole) "
           "including zero.\n");
    exit(1);
  }

  stack_item_t fact = 1;
  for (stack_item_t n = 1; n <= a; n++) {
    fact = fact * n;
  }

  return fact;
}

int parse_number_to_buf(char src[], size_t *i, char *buf, size_t *buf_i) {
  size_t srclen = strlen(src);
  while (isdigit(src[*i]) && *i < srclen) {
    if (*buf_i >= NUM_BUF_SIZE - 1) {
      printf("error: only supports %d characters to represent numbers in "
             "buffers.\n",
             NUM_BUF_SIZE);
      return 1;
    }
    buf[(*buf_i)++] = src[(*i)++];
  }
  return 0;
}

bool checkstr(char check[], char src[], size_t *i) {
  size_t srclen = strlen(src);
  size_t checklen = strlen(check);
  if (checklen + (*i) > srclen)
    return false;

  for (size_t j = 0; j < checklen; j++)
    if (src[(*i) + j] != check[j])
      return false;
  return true;
}

int parse_expression(args_t *args, stack_t *dest, registry_t *registry,
                     char src[], size_t *i) {
  size_t srclen = strlen(src);
  if (i == NULL || *i < 0 || *i >= srclen) {
    printf(
        "error: internal. expression parser got malformed index parameter.\n");
    return 1;
  }

  while (1) {
    if (src[*i] == ')' || src[*i] == '\0' || *i >= srclen) {
      break;
    } else if (isdigit(src[*i]) ||
               (src[*i] == '-' && *i + 1 < srclen && isdigit(src[*i + 1]))) {
      char buf[NUM_BUF_SIZE];
      size_t buf_i = 0;
      if (src[*i] == '-') {
        buf[0] = '-';
        buf_i++;
        (*i)++;
      }

      if (parse_number_to_buf(src, i, buf, &buf_i) != 0)
        return -1;

      if (src[*i] == '.') {
        (*i)++;
        buf[buf_i++] = '.';
        if (parse_number_to_buf(src, i, buf, &buf_i) != 0)
          return -1;
      }

      buf[buf_i] = '\0';

      char *e;
      errno = 0;
      stack_item_t num = strtold(buf, &e);
      if (*e != '\0' || errno != 0) {
        printf("error: could not parse input as long double. (input=\"%s\")\n",
               buf);
        return -1;
      }

      memset(buf, 0, sizeof(buf));
      stack_push(dest, num);
      continue;
    }

    // check for registry entries
    if (src[*i] == '$' && (src[(*i) + 1] >= '0' && src[(*i) + 1] <= '9') &&
        registry != NULL) {
      (*i)++;

      char buf[16];
      size_t buf_i = 0;
      if (parse_number_to_buf(src, i, buf, &buf_i) != 0)
        return -1;
      buf[buf_i] = '\0';

      errno = 0;
      char *e;
      size_t j = strtol(buf, &e, 10);
      if (errno == ERANGE || e == buf || *e != '\0') {
        printf(
            "error: could not parse index for registry entry. (input=\"%s\")\n",
            buf);
        return -1;
      }

      if (j < 0 || j >= (sizeof(*registry) / sizeof((*registry)[0]))) {
        printf("error: registry index out of bounds.\n");
        return -1;
      }

      stack_push(dest, (*registry)[j]);
    }

    // check for possible unary operations
    static unary_operation_t unary_operations[] = {
        {.name = "inv", .func = op_inv, .fmt = "1/%Lf = %Lf"},
        {.name = "abs", .func = op_abs, .fmt = UNRY_FN_FMT("abs")},
        {.name = "fact", .func = op_fact, .fmt = UNRY_FN_FMT("fact")},
        {.name = "sin", .func = sinl, .fmt = UNRY_FN_FMT("sin")},
        {.name = "cos", .func = cosl, .fmt = UNRY_FN_FMT("cos")},
        {.name = "tan", .func = tanl, .fmt = UNRY_FN_FMT("tan")},
        {.name = "asin", .func = asinl, .fmt = UNRY_FN_FMT("asin")},
        {.name = "acos", .func = acosl, .fmt = UNRY_FN_FMT("acos")},
        {.name = "atan", .func = atanl, .fmt = UNRY_FN_FMT("atan")}};

    bool hit_unary_operation = false;
    for (size_t j = 0;
         j < (sizeof(unary_operations) / (sizeof(unary_operations[0]))); j++) {
      if (checkstr(unary_operations[j].name, src, i)) {
        if (unary_operation(dest, args, unary_operations[j].func,
                            unary_operations[j].fmt) != 0) {
          return -1;
        }
        (*i) += strlen(unary_operations[j].name);
        hit_unary_operation = true;
        break;
      }
    }

    if (hit_unary_operation) {
      continue;
    }

    // check other possibilities
    switch (src[*i]) {
    case ' ':
      break;
    case '(':
      if (++*i >= srclen) {
        printf("error: found open parenthesis but nothing following it.\n");
        return -1;
      }

      stack_t expr_stack = {.items = {0}, .length = 0};
      int result = parse_expression(args, &expr_stack, registry, src, i);
      if (result != 0)
        return result;
      if (expr_stack.length != 1) {
        printf("error: all items on the stack need to be used. "
               "(expression.c:83)\n");
        return -1;
      }
      stack_append(dest, &expr_stack);
      break;
    case '+':
      if (binary_operation(dest, args, op_add, BINOP_FMT("+")) != 0)
        return -1;
      break;
    case '-':
      if (binary_operation(dest, args, op_sub, BINOP_FMT("-")) != 0)
        return -1;
      break;
    case '*':
      if (binary_operation(dest, args, op_mul, BINOP_FMT("*")) != 0)
        return -1;
      break;
    case '/':
      if (binary_operation(dest, args, op_div, BINOP_FMT("/")) != 0)
        return -1;
      break;
    case '%':
      if (binary_operation(dest, args, op_mod, BINOP_FMT("mod")) != 0)
        return -1;
      break;
    case '!':
      if (unary_operation(dest, args, op_fact, UNRY_FN_FMT("fact")) != 0)
        return -1;
      break;
    default:
      printf("error: unknown operator '%c' (pos: %zu, code: %d).\n", src[*i],
             *i, src[*i]);
      return -1;
    }

    (*i)++;
  }

  return 0;
}
