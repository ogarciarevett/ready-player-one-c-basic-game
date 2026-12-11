#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "game.h"
#include "storage.h"

/* Borra los archivos de prueba para que cada test empiece limpio */
void limpiar_archivos_mock(void) {
    remove(STORAGE_FILE);
    remove(HISTORY_FILE);
}

/* Test 1: Comprobar que una partida nueva empieza con los valores por defecto */
void test_valores_por_defecto(void) {
    GameState state;
    game_init_default(&state, "Parzival");

    assert(strcmp(state.playerName, "Parzival") == 0);
    assert(state.currentTurn == 0);
    assert(state.lifes == MAX_TURNOS);
    assert(state.coinsAmount == 0);

    printf("[OK] test_valores_por_defecto\n");
}

/* Test 2: Comprobar cuando se gana (>= 30 monedas) y cuando termina la partida */
void test_victoria_y_fin_de_juego(void) {
    GameState state;
    game_init_default(&state, "Art3mis");

    /* Con 29 monedas aun no gana ni termina */
    state.coinsAmount = 29;
    assert(game_is_victory(&state) == 0);
    assert(game_is_over(&state) == 0);

    /* Con 30 monedas gana y termina */
    state.coinsAmount = 30;
    assert(game_is_victory(&state) == 1);
    assert(game_is_over(&state) == 1);

    /* Sin monedas pero en el turno 5, pierde y termina */
    state.coinsAmount = 10;
    state.currentTurn = MAX_TURNOS;
    state.lifes = 0;
    assert(game_is_victory(&state) == 0);
    assert(game_is_over(&state) == 1);

    printf("[OK] test_victoria_y_fin_de_juego\n");
}

/* Test 3: Simular un archivo guardado (mock) y comprobar que se carga bien */
void test_cargar_partida_desde_archivo_mock(void) {
    limpiar_archivos_mock();

    /* Creamos un archivo falso con una partida a medias */
    FILE *mock = fopen(STORAGE_FILE, "w");
    assert(mock != NULL);
    fprintf(mock, "currentTurn=2\n");
    fprintf(mock, "lifes=3\n");
    fprintf(mock, "coinsAmount=20\n");
    fclose(mock);

    /* Cargamos ese archivo con la funcion real del juego */
    GameState state;
    int hayPartidaGuardada = storage_load_or_init(&state, "Parzival");

    assert(hayPartidaGuardada == 1);
    assert(state.currentTurn == 2);
    assert(state.lifes == 3);
    assert(state.coinsAmount == 20);

    limpiar_archivos_mock();
    printf("[OK] test_cargar_partida_desde_archivo_mock\n");
}

/* Test 4: Si el archivo mock esta roto, el juego lo reinicia sin fallar */
void test_archivo_mock_corrupto_resetea(void) {
    limpiar_archivos_mock();

    FILE *mock = fopen(STORAGE_FILE, "w");
    assert(mock != NULL);
    fprintf(mock, "texto invalido\n");
    fclose(mock);

    GameState state;
    int hayPartidaGuardada = storage_load_or_init(&state, "Parzival");

    assert(hayPartidaGuardada == 0);
    assert(state.currentTurn == 0);
    assert(state.lifes == MAX_TURNOS);
    assert(state.coinsAmount == 0);

    limpiar_archivos_mock();
    printf("[OK] test_archivo_mock_corrupto_resetea\n");
}

/* Test 5: Flujo simple de guardar turno, volver a leer y reiniciar */
void test_flujo_simple_guardar_y_reiniciar(void) {
    limpiar_archivos_mock();

    GameState state;
    game_init_default(&state, "Parzival");

    /* Simulamos 2 turnos con desafio sencillo (+5 monedas cada uno) */
    state.currentTurn = 2;
    state.lifes = MAX_TURNOS - 2;
    state.coinsAmount = 10;
    assert(storage_save_state(&state) == 1);

    /* Leemos de nuevo desde el archivo mock */
    GameState cargado;
    assert(storage_load_or_init(&cargado, "Parzival") == 1);
    assert(cargado.currentTurn == 2);
    assert(cargado.coinsAmount == 10);

    /* Al reiniciar, vuelve a turno 0 */
    assert(storage_reset_state("Parzival") == 1);
    assert(storage_load_or_init(&cargado, "Parzival") == 0);
    assert(cargado.currentTurn == 0);
    assert(cargado.coinsAmount == 0);

    limpiar_archivos_mock();
    printf("[OK] test_flujo_simple_guardar_y_reiniciar\n");
}

/* Test 6: Guardar el historial en el archivo mock de oasis y comprobar su texto */
void test_guardar_historial_mock(void) {
    limpiar_archivos_mock();

    GameState state;
    game_init_default(&state, "Parzival");
    state.currentTurn = 3;
    state.coinsAmount = 30;

    assert(storage_append_history(&state, "Nivel desbloqueado") == 1);

    /* Leemos el archivo mock generado para verificar que contiene los datos */
    FILE *file = fopen(HISTORY_FILE, "r");
    assert(file != NULL);

    char contenido[512] = "";
    char linea[128];
    while (fgets(linea, sizeof(linea), file) != NULL) {
        strcat(contenido, linea);
    }
    fclose(file);

    assert(strstr(contenido, "Jugador: Parzival") != NULL);
    assert(strstr(contenido, "Turnos utilizados: 3") != NULL);
    assert(strstr(contenido, "Monedas virtuales: 30") != NULL);
    assert(strstr(contenido, "Resultado: Nivel desbloqueado") != NULL);

    limpiar_archivos_mock();
    printf("[OK] test_guardar_historial_mock\n");
}

int main(void) {
    printf("=== EJECUTANDO TESTS ===\n");

    test_valores_por_defecto();
    test_victoria_y_fin_de_juego();
    test_cargar_partida_desde_archivo_mock();
    test_archivo_mock_corrupto_resetea();
    test_flujo_simple_guardar_y_reiniciar();
    test_guardar_historial_mock();

    printf("=== TODOS LOS TESTS PASARON (6/6) ===\n");
    return 0;
}
