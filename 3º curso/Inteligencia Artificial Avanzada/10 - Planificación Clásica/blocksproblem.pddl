(define (problem hacer-torre-A-B-C) ;problema
(:domain mundo-bloques) ;dominio
(:objects ;objetos
a b c table)
(:init ;estado inicial
(on a table)
(on b table)
(on c table)
(clear a)
(clear b)
(clear c)
)
(:goal (and (on a b) (on b c)));objetivo
)
