# Platform Game

## main.ts
Punto de entrada. Busca el canvas `#main-canvas`, crea el modelo (`GameModel`, con los niveles de `GAME_LEVELS`), la vista (`GameView`) y el controlador (`GameController`), y arranca el juego con `controller.start()`.

## GameController
`start()` llama a `startLevel(0, 3)`: empieza el primer nivel con 3 vidas. `GAME_LEVELS` (en `GameLevels.ts`) contiene los niveles en formato de grilla de texto donde cada carácter es un objeto.

`startLevel(index, lives)` reinicia el modelo, carga el nivel, conecta los sonidos con el `AudioManager`, monta la vista y lanza el bucle de animación. Cuando el nivel termina, `onLevelFinished(status)` decide qué hacer:
- `status === 'lost'`: se pierde una vida. Si quedan vidas se repite el mismo nivel; si no, *game over* y se vuelve al primer nivel con 3 vidas.
- Si era el último nivel, suena el fin del juego y se vuelve a empezar.
- Si no, se carga el siguiente nivel.
