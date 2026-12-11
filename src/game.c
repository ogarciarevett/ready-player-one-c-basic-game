#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "storage.h"
#include "ui.h"

void game_init_default(GameState *state, const char *playerName) {
    if (playerName != NULL && playerName[0] != '\0') {
        strncpy(state->playerName, playerName, MAX_NOMBRE_JUGADOR - 1);
        state->playerName[MAX_NOMBRE_JUGADOR - 1] = '\0';
    } else {
        strncpy(state->playerName, "Jugador", MAX_NOMBRE_JUGADOR - 1);
        state->playerName[MAX_NOMBRE_JUGADOR - 1] = '\0';
    }

    state->currentTurn = 0;
    state->lifes = MAX_TURNOS;
    state->coinsAmount = 0;
}

int game_is_victory(const GameState *state) {
    return state->coinsAmount >= OBJETIVO_MONEDAS;
}

int game_is_over(const GameState *state) {
    return game_is_victory(state) || state->currentTurn >= MAX_TURNOS || state->lifes <= 0;
}

static int generate_challenge_random(void) {
    /* Genera un numero pseudoaleatorio uniforme en el rango [1, 2] */
    return (rand() % 2) + 1;
}

static void resolve_easy_challenge(GameState *state) {
    state->coinsAmount += RECOMPENSA_SENCILLO;
    printf("Desafio sencillo superado! Has conseguido +%d monedas.\n", RECOMPENSA_SENCILLO);
}

static void resolve_hard_challenge(GameState *state) {
    int number = generate_challenge_random();
    ui_show_random_scene(number);

    if (number == 1) {
        state->coinsAmount += RECOMPENSA_DIFICIL_EXITO;
        printf("Desafio dificil superado! (Salio 1). Has conseguido +%d monedas.\n",
               RECOMPENSA_DIFICIL_EXITO);
    } else {
        state->coinsAmount -= PENALIZACION_DIFICIL_FALLO;
        if (state->coinsAmount < 0) {
            state->coinsAmount = 0;
        }
        printf("Has fallado el desafio dificil (Salio 2). Pierdes -%d monedas.\n",
               PENALIZACION_DIFICIL_FALLO);
    }
}

void game_run_loop(GameState *state) {
    /* Bucle principal de turnos */
    while (!game_is_over(state)) {
        if (state->currentTurn == 0) {
            printf("\nIniciando el primer turno con valores por defecto...\n");
        } else {
            printf("\nContinuando desde el ultimo turno guardado (turno %d)...\n",
                   state->currentTurn);
        }

        ui_show_turn_header(state);
        TipoDesafio desafio = ui_ask_challenge_type();

        if (desafio == DESAFIO_GUARDAR_Y_SALIR) {
            storage_save_state(state);
            printf("\nProgreso guardado en %s. Volviendo al menu principal...\n", STORAGE_FILE);
            return;
        }

        state->currentTurn++;
        state->lifes = MAX_TURNOS - state->currentTurn;

        if (desafio == DESAFIO_SENCILLO) {
            resolve_easy_challenge(state);
        } else {
            resolve_hard_challenge(state);
        }

        /* Guardar progreso al final de cada turno */
        storage_save_state(state);

        /* Mostrar resultado del turno */
        ui_show_turn_result(state);

        /* Validar cantidad de monedas */
        if (game_is_victory(state)) {
            printf("\nHas alcanzado el objetivo de %d monedas!\n", OBJETIVO_MONEDAS);
            break;
        }
    }

    const char *resultado = game_is_victory(state) ? "Nivel desbloqueado" : "Nivel no superado";
    ui_show_game_over(state, resultado);

    if (storage_append_history(state, resultado)) {
        printf("Partida guardada correctamente en %s.\n", HISTORY_FILE);
    }

    /* Reiniciar storage.txt para la siguiente partida */
    storage_reset_state(state->playerName);
}
