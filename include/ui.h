#ifndef UI_H
#define UI_H

#include <stddef.h>
#include "game.h"

void ui_show_banner(void);
void ui_read_player_name(char *buffer, size_t size);
int ui_read_int_in_range(const char *prompt, int min, int max, int *outValue);
OpcionMenu ui_show_menu(const char *playerName, int hasSavedGame);
void ui_show_turn_header(const GameState *state);
TipoDesafio ui_ask_challenge_type(void);
void ui_show_random_scene(int randomNumber);
void ui_show_turn_result(const GameState *state);
void ui_show_game_over(const GameState *state, const char *resultado);

#endif /* UI_H */
