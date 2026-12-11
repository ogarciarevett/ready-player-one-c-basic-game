#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "storage.h"
#include "ui.h"

int main(void) {
    char playerName[MAX_NOMBRE_JUGADOR];
    GameState state;
    int running = 1;

    /* Inicializar la semilla aleatoria una sola vez */
    srand((unsigned int)time(NULL));

    ui_show_banner();
    ui_read_player_name(playerName, sizeof(playerName));

    while (running) {
        int hasSavedGame = storage_load_or_init(&state, playerName);
        OpcionMenu opcion = ui_show_menu(playerName, hasSavedGame);

        switch (opcion) {
            case MENU_JUGAR:
                game_run_loop(&state);
                break;

            case MENU_NUEVA_PARTIDA:
                storage_reset_state(playerName);
                game_init_default(&state, playerName);
                game_run_loop(&state);
                break;

            case MENU_VER_HISTORIAL:
                storage_print_history();
                break;

            case MENU_SALIR:
                printf("\nHasta pronto, %s!\n", playerName);
                running = 0;
                break;

            default:
                break;
        }
    }

    return 0;
}
