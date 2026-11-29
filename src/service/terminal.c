#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>

// apagar o terminal para sobrar espaço para o jogo
void limpar_terminal(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pausar_terminal(void) {
    printf("\nPressione ENTER para continuar...");
    fflush(stdout); // esperar o stdout sair antes
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
