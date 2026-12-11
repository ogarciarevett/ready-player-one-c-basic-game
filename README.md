# Ready Player One: El Desafío de OASIS (C)

Proyecto modular en C para la actividad de turnos con persistencia de progreso (`storage.txt`) e historial de partidas (`oasis.txt`), siguiendo el diagrama de flujo definido.

## Estructura del proyecto

```text
class-activity-turns/
├── Makefile
├── README.md
├── include/
│   ├── game.h       # Constantes, tipos (GameState) y lógica principal de turnos
│   ├── storage.h    # Persistencia de estado (storage.txt) e historial (oasis.txt)
│   └── ui.h         # Menús, validación segura de entrada y mensajes en consola
└── src/
    ├── main.c       # Punto de entrada: semilla aleatoria, nombre del jugador y menú
    ├── game.c       # Bucle de turnos, desafíos sencillo/difícil y condición de victoria
    ├── storage.c    # Lectura/escritura de { currentTurn, lifes, coinsAmount } y oasis.txt
    └── ui.c         # Interfaz de consola y lectura robusta de números (sin bucles infinitos)
└── tests/
    └── test_game.c  # Tests simples con archivos mock (storage y oasis)
```

## Compilar y ejecutar

```bash
make
make run
make test
```

Para limpiar los archivos compilados y los ficheros generados:

```bash
make clean
```

## Reglas del juego

- **Turnos máximos (`MAX_TURNOS`)**: `5`
- **Objetivo de monedas (`OBJETIVO_MONEDAS`)**: `30`
- **Desafío sencillo**: `+5` monedas garantizadas.
- **Desafío difícil**: genera un número aleatorio `1` o `2`:
  - `1`: `+15` monedas.
  - `2`: `-5` monedas (nunca baja de `0`).
- **Persistencia**:
  - `storage.txt` guarda `{ currentTurn, lifes, coinsAmount }` al final de cada turno para poder continuar una partida interrumpida.
  - `oasis.txt` guarda el registro histórico de todas las partidas finalizadas.
