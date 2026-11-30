(define (domain ochopuzzle)
(:requirements :strips)

(:predicates (ficha-en ?x ?l)
             (adjacent ?l1 ?l2)
             (empty ?l))


(:action move
:parameters (?x ?from ?to)
:precondition (and (ficha-en ?x ?from)
                   (adjacent ?from ?to)
                   (empty ?to))
:effect (and (empty ?from)
             (ficha-en ?x ?to)
             (not (empty ?to))
             (not (ficha-en ?x ?from))))
             )
