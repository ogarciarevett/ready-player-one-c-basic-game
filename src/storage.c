#include <stdio.h>
#include <string.h>
#include "storage.h"

int storage_save_state(const GameState *state) {
    FILE *file = fopen(STORAGE_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: No se pudo guardar el estado en %s.\n", STORAGE_FILE);
        return 0;
    }

    fprintf(file, "currentTurn=%d\n", state->currentTurn);
    fprintf(file, "lifes=%d\n", state->lifes);
    fprintf(file, "coinsAmount=%d\n", state->coinsAmount);

    fclose(file);
    return 1;
}

int storage_reset_state(const char *playerName) {
    GameState fresh;
    game_init_default(&fresh, playerName);
    return storage_save_state(&fresh);
}

int storage_load_or_init(GameState *state, const char *playerName) {
    game_init_default(state, playerName);

    FILE *file = fopen(STORAGE_FILE, "r");
    if (file == NULL) {
        storage_save_state(state);
        return 0;
    }

    int turn = 0;
    int lifes = MAX_TURNOS;
    int coins = 0;

    int parsed = fscanf(file,
                        "currentTurn=%d\nlifes=%d\ncoinsAmount=%d\n",
                        &turn, &lifes, &coins);
    fclose(file);

    /* Validar integridad de los datos leidos */
    if (parsed != 3 || turn < 0 || turn >= MAX_TURNOS || coins < 0 || coins >= OBJETIVO_MONEDAS) {
        game_init_default(state, playerName);
        storage_save_state(state);
        return 0;
    }

    state->currentTurn = turn;
    state->lifes = MAX_TURNOS - turn;
    state->coinsAmount = coins;

    /* Normalizar si lifes en disco no coincidia con MAX_TURNOS - turn */
    if (lifes != state->lifes) {
        storage_save_state(state);
    }

    return state->currentTurn > 0;
}

int storage_append_history(const GameState *state, const char *resultado) {
    FILE *file = fopen(HISTORY_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Error: No se pudo abrir %s para guardar la partida.\n", HISTORY_FILE);
        return 0;
    }

    fprintf(file, "--- Registro de partida ---\n\n");
    fprintf(file, "Jugador: %s\n\n", state->playerName);
    fprintf(file, "Turnos utilizados: %d\n\n", state->currentTurn);
    fprintf(file, "Monedas virtuales: %d\n\n", state->coinsAmount);
    fprintf(file, "Resultado: %s\n\n", resultado);

    fclose(file);
    return 1;
}

void storage_print_history(void) {
    FILE *file = fopen(HISTORY_FILE, "r");
    if (file == NULL) {
        printf("\nAun no hay partidas registradas en %s.\n", HISTORY_FILE);
        return;
    }

    printf("\n=== HISTORIAL DE PARTIDAS (%s) ===\n\n", HISTORY_FILE);
    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        fputs(line, stdout);
    }
    fclose(file);
}
