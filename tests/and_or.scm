(define (displayln a) (display a) (newline))

(displayln (and #f #f)) ; => #f
(displayln (and #f #t)) ; => #f
(displayln (and #t #f)) ; => #f
(displayln (and #t #t)) ; => #t

(displayln (or #f #f)) ; => #f
(displayln (or #f #t)) ; => #t
(displayln (or #t #f)) ; => #t
(displayln (or #t #t)) ; => #t

;; if the first value passed to `and` is truthy, it returns the second one whatever it is
(displayln (and 5 #t)) ; => #t
(displayln (and 3 #f)) ; => #f
(displayln (and #f 1)) ; => #f
(displayln (and #t 7)) ; => 7

;; `or` should return the first truthy value even if it's not #t
(displayln (or 5 #t)) ; => 5
(displayln (or 3 #f)) ; => 3
(displayln (or #f 1)) ; => 1
(displayln (or #t 7)) ; => #t

;; (car (list)) shouldn't error in this case because it never gets evaluated
(displayln (and #f (car (list)))) ; => #f
(displayln (or #t  (car (list)))) ; => #t

(displayln (or #f (car (list))))
; => error: expected a cons
; =>  29 | (displayln (or #f (car (list))))
; =>     |                        ^^^^^^
