(define (problem ejercicio)

(:domain ochopuzzle)

(:objects
  ficha1 ficha2 ficha3 ficha4 ficha5 ficha6 ficha7 ficha8
  c1-3 c2-3 c3-3
  c1-2 c2-2 c3-2
  c1-1 c2-1 c3-1)

(:init

(ficha-en ficha1 c3-1)
(ficha-en ficha2 c1-1)
(ficha-en ficha3 c2-1)
(ficha-en ficha4 c2-2)
(ficha-en ficha5 c1-2)
(ficha-en ficha6 c3-3)
(ficha-en ficha7 c3-2)
(ficha-en ficha8 c1-3)
(empty c2-3)

(adjacent c1-1 c2-1)
(adjacent c1-1 c1-2)
(adjacent c1-2 c2-2)
(adjacent c1-2 c1-1)
(adjacent c1-2 c1-3)
(adjacent c1-3 c2-3)
(adjacent c1-3 c1-2)

(adjacent c2-1 c3-1)
(adjacent c2-1 c2-2)
(adjacent c2-1 c1-1)
(adjacent c2-2 c3-2)
(adjacent c2-2 c2-3)
(adjacent c2-2 c1-2)
(adjacent c2-2 c2-1)
(adjacent c2-3 c3-3)
(adjacent c2-3 c2-2)
(adjacent c2-3 c1-3)

(adjacent c3-1 c2-1)
(adjacent c3-1 c3-2)
(adjacent c3-2 c2-2)
(adjacent c3-2 c3-1)
(adjacent c3-2 c3-3)
(adjacent c3-3 c2-3)
(adjacent c3-3 c3-2)
)

(:goal (and
(ficha-en ficha1 c2-3)
(ficha-en ficha2 c3-3)
(ficha-en ficha3 c1-2)
(ficha-en ficha4 c2-2)
(ficha-en ficha5 c3-2)
(ficha-en ficha6 c1-1)
(ficha-en ficha7 c2-1)
(ficha-en ficha8 c3-1)
(empty c1-3)
)
))

