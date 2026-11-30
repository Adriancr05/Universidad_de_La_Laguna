(define (problem hacer-torre-C-B-A) ;problema
(:domain mundo-bloques) ;dominio
(:objects ;objetos
a b c table)
(:init ;estado inicial
(on a b)
(on b c)
(on c table)
(clear a)
)
(:goal (and (on c b) (on b a)));objetivo
)
