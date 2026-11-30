# spl

simple math equation solver written in c.

## features

- addition
- subtraction
- multiplication
- division
- modulo
- [postfix notation](https://w.wiki/8KhJ)
- parenthesis (why would you use them in postfix notation?)
- probably memory leaks?

## roadmap

- [x] implement floating point numbers
- [x] add command line flags
    - [x] verbose output (print result for each operation as well)
    - [x] stack dump (enable or disable stack dumps on error messages. preferrably, the default should be no)
- [ ] implement a RNG (`[<min> <max>] rng` -> `op_rand(min, max) = min + rand() * (max - min)`)
- [x] implement unary operator `inv` (calculate inverses via 1/x)
- [ ] implement simple math functions (those are just binary or unary operators, e.g. `(3 5 max)`)
    - [ ] trigonometry: sin, cos, tan + inverses
    - [x] abs
    - [ ] max, min, clamp (`<num> <min> <max> clamp`)
    - [ ] ceil, floor, round
    - [ ] exp, ln; maybe even log2 log10
    - [x] fact (simple factorial, argument has to be integer)
    - [ ] root function (sqrt, cbrt, n-root?)
    - [ ] pot function (`<base> <exp> pot` -> `base^exp`)

## self compile

```sh
$ make
$ ./spl --help
```
