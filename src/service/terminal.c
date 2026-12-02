#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int esperar_opcao(void) {
    char buffer[50];
    char extra;
	int opcao;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
	    return -2;
	}

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
	    int c;
	    while ((c = getchar()) != '\n' && c != EOF) {}
        return -1;
	}

    if (sscanf(buffer, "%d %c", &opcao, &extra) != 1) {
	    return -1;
	}

    return opcao;
}
