(define (displayln a) (display a) (newline))

;; numbers
(displayln 42)                      ; => 42
(displayln -7)                      ; => -7
(displayln 2.5)                     ; => 2.5
(displayln (/ 1 3))                 ; => 0.333333333333333
(displayln (/ 1 4))                 ; => 0.25

;; booleans
(displayln #t)                      ; => #t
(displayln #f)                      ; => #f

;; strings
(displayln "hello world")           ; => hello world

;; lists
(displayln (list))                  ; => ()
(displayln (list 1 2 3))            ; => (1 2 3)
(displayln (list 1 (list 2 3) 4))   ; => (1 (2 3) 4)
(displayln (list (list)))           ; => (())

;; dotted pairs
(displayln (cons 1 2))              ; => (1 . 2)
(displayln (cons 1 (cons 2 3)))     ; => (1 2 . 3)
(displayln (cons (cons 1 2) 3))     ; => ((1 . 2) . 3)

;; procedures
(displayln (lambda () 0))           ; => #<closure ()>
(displayln (lambda (x) x))          ; => #<closure (x)>
(displayln (lambda (a b) a))        ; => #<closure (a b)>
(displayln displayln)               ; => #<closure (a)>
(displayln display)                 ; => #<builtin>
(displayln +)                       ; => #<builtin>
