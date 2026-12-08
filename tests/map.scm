(define displayln
  (lambda (a)
    (display a)
    (newline)))

(define map
  (lambda (f l)
    (if (null? l)
        ()
        (cons (f (car l)) (map f (cdr l))))))

(define square (lambda (x) (* x x)))

(define numbers (list 1 2 3 4 5))

(displayln (map square numbers)) ; => (1 4 9 16 25)
