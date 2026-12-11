#ifndef STORAGE_H
#define STORAGE_H

#include "game.h"

#ifndef STORAGE_FILE
#define STORAGE_FILE "storage.txt"
#endif

#ifndef HISTORY_FILE
#define HISTORY_FILE "oasis.txt"
#endif

/*
 * Lee el estado desde storage.txt ({ currentTurn, lifes, coinsAmount }).
 * Si el archivo no existe o esta corrupto, lo inicializa con los valores por defecto.
 * Devuelve 1 si existe una partida en curso (currentTurn > 0), 0 en caso contrario.
 */
int storage_load_or_init(GameState *state, const char *playerName);

/* Guarda el estado actual de la partida en storage.txt */
int storage_save_state(const GameState *state);

/* Reinicia storage.txt a los valores por defecto para una nueva partida */
int storage_reset_state(const char *playerName);

/* Anade el resumen final de una partida terminada a oasis.txt */
int storage_append_history(const GameState *state, const char *resultado);

/* Muestra en consola el historial de partidas guardadas en oasis.txt */
void storage_print_history(void);

#endif /* STORAGE_H */
