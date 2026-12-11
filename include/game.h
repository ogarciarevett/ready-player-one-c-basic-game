#ifndef GAME_H
#define GAME_H

#define MAX_TURNOS 5
#define OBJETIVO_MONEDAS 30
#define RECOMPENSA_SENCILLO 5
#define RECOMPENSA_DIFICIL_EXITO 15
#define PENALIZACION_DIFICIL_FALLO 5
#define MAX_NOMBRE_JUGADOR 64

typedef enum {
    DESAFIO_SENCILLO = 1,
    DESAFIO_DIFICIL = 2,
    DESAFIO_GUARDAR_Y_SALIR = 3
} TipoDesafio;

typedef enum {
    MENU_JUGAR = 1,
    MENU_NUEVA_PARTIDA = 2,
    MENU_VER_HISTORIAL = 3,
    MENU_SALIR = 4
} OpcionMenu;

typedef struct {
    char playerName[MAX_NOMBRE_JUGADOR];
    int currentTurn;
    int lifes;
    int coinsAmount;
} GameState;

void game_init_default(GameState *state, const char *playerName);
int game_is_victory(const GameState *state);
int game_is_over(const GameState *state);
void game_run_loop(GameState *state);

#endif /* GAME_H */
