# lisp-interpreter

[![test](https://github.com/husarov-hlib/lisp-interpreter/actions/workflows/test.yml/badge.svg)](https://github.com/husarov-hlib/lisp-interpreter/actions/workflows/test.yml)

A small Scheme-like Lisp interpreter written from scratch in C.

## Examples

Every example is checked by `make test` in CI.

### Fibonacci

```scheme
(define (fib n)
  (if (< n 2)
      n
      (+ (fib (- n 1)) (fib (- n 2)))))

(display (fib 20)) ; => 6765
(newline)
```

### Square root with Newton's method

```scheme
(define (newton x n count)
  (if (= count 0)
      x
      (newton (/ (+ x (/ n x)) 2) n (- count 1))))

(define (sqrt x) (newton 1 x 10))

(display (sqrt 2)) ; => 1.41421356237309
(newline)
```

### Accessing an undefined variable

```scheme
(display (+ 1 undefined-variable))
; => error: symbol not defined
; =>   1 | (display (+ 1 undefined-variable))
; =>     |               ^^^^^^^^^^^^^^^^^^
```

### Passing the wrong number of arguments

```scheme
(define (square x) (* x x))

(display (square 1 2))
; => error: expected 1 operands, got 2
; =>   3 | (display (square 1 2))
; =>     |          ^^^^^^^^^^^^
```
