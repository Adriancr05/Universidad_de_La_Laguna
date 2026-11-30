(define (domain mundo-bloques);dominio
(:requirements :strips)

(:predicates (on ?x ?y);predicados
(clear ?x))

(:action move;acciones
:parameters (?b ?x ?y)
:precondition (and (on ?b ?x) (clear ?b) (clear ?y))
:effect (and (not (on ?b ?x))
(not (clear ?y))
(on ?b ?y)
(clear ?x)))

(:action move-to-table
:parameters (?b ?x)
:precondition (and (on ?b ?x) (clear ?b))
:effect (and (not (on ?b ?x))
(on ?b table)
(clear ?x)))
)
