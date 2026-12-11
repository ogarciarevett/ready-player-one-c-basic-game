#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"

static void discard_remaining_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Descartar caracteres sobrantes del buffer */
    }
}

void ui_show_banner(void) {
    printf("===============================================\n");
    printf("   READY PLAYER ONE: EL DESAFIO DE OASIS\n");
    printf("===============================================\n");
}

void ui_read_player_name(char *buffer, size_t size) {
    printf("\nIntroduce el nombre del jugador: ");
    if (fgets(buffer, (int)size, stdin) == NULL) {
        strncpy(buffer, "Jugador", size - 1);
        buffer[size - 1] = '\0';
        return;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        discard_remaining_line();
    }

    /* Si el usuario solo presiono Enter o espacios, usar nombre por defecto */
    size_t i = 0;
    while (buffer[i] != '\0' && isspace((unsigned char)buffer[i])) {
        i++;
    }
    if (buffer[i] == '\0') {
        strncpy(buffer, "Jugador", size - 1);
        buffer[size - 1] = '\0';
    }
}

int ui_read_int_in_range(const char *prompt, int min, int max, int *outValue) {
    char line[128];

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0; /* EOF */
        }

        if (strchr(line, '\n') == NULL) {
            discard_remaining_line();
        }

        char *endPtr = NULL;
        errno = 0;
        long value = strtol(line, &endPtr, 10);

        while (endPtr != NULL && isspace((unsigned char)*endPtr)) {
            endPtr++;
        }

        if (errno == 0 && endPtr != line && *endPtr == '\0' &&
            value >= min && value <= max && value >= INT_MIN && value <= INT_MAX) {
            *outValue = (int)value;
            return 1;
        }

        printf("Opcion no valida. Introduce un numero entre %d y %d.\n", min, max);
    }
}

OpcionMenu ui_show_menu(const char *playerName, int hasSavedGame) {
    int opcion = MENU_SALIR;

    printf("\n--- MENU PRINCIPAL (%s) ---\n", playerName);
    if (hasSavedGame) {
        printf("1. Continuar partida guardada\n");
    } else {
        printf("1. Iniciar juego\n");
    }
    printf("2. Nueva partida (reiniciar progreso)\n");
    printf("3. Ver historial de partidas\n");
    printf("4. Salir\n");

    if (!ui_read_int_in_range("Elige una opcion (1-4): ", MENU_JUGAR, MENU_SALIR, &opcion)) {
        return MENU_SALIR;
    }

    return (OpcionMenu)opcion;
}

void ui_show_turn_header(const GameState *state) {
    printf("\n--- Turno %d de %d ---\n", state->currentTurn + 1, MAX_TURNOS);
    printf("Jugador: %s | Turnos restantes (vidas): %d | Monedas: %d / %d\n",
           state->playerName, state->lifes, state->coinsAmount, OBJETIVO_MONEDAS);
}

TipoDesafio ui_ask_challenge_type(void) {
    int opcion = DESAFIO_GUARDAR_Y_SALIR;

    printf("1. Participar en un desafio sencillo (+%d monedas)\n", RECOMPENSA_SENCILLO);
    printf("2. Participar en un desafio dificil (+%d o -%d monedas)\n",
           RECOMPENSA_DIFICIL_EXITO, PENALIZACION_DIFICIL_FALLO);
    printf("3. Guardar y volver al menu\n");

    if (!ui_read_int_in_range("Elige una opcion (1-3): ",
                              DESAFIO_SENCILLO, DESAFIO_GUARDAR_Y_SALIR, &opcion)) {
        return DESAFIO_GUARDAR_Y_SALIR;
    }

    return (TipoDesafio)opcion;
}

void ui_show_random_scene(int randomNumber) {
    printf("\n[Escena aleatoria] Generando resultado entre 1 y 2...\n");
    printf("[Escena aleatoria] Numero generado: %d\n", randomNumber);
}

void ui_show_turn_result(const GameState *state) {
    printf("Estado guardado -> Turno: %d/%d | Vidas: %d | Monedas acumuladas: %d\n",
           state->currentTurn, MAX_TURNOS, state->lifes, state->coinsAmount);
}

void ui_show_game_over(const GameState *state, const char *resultado) {
    printf("\n===============================================\n");
    printf("              FIN DE LA PARTIDA\n");
    printf("===============================================\n");
    printf("Jugador: %s\n", state->playerName);
    printf("Resultado: %s\n", resultado);
    printf("Turnos utilizados: %d\n", state->currentTurn);
    printf("Monedas virtuales conseguidas: %d\n", state->coinsAmount);
}
