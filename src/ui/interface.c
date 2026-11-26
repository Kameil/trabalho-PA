#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>

#include "interface.h"

int exibir_menu(void)
{
    char entrada[64];

    while (1) {
        printf("\n=== ARENA DOS ALGORITMOS ===\n");
        printf("1. Nova partida\n");
        printf("2. Continuar partida salva\n");
        printf("3. Ver ranking\n");
        printf("4. Instrucoes\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        fflush(stdout);

        if (fgets(entrada, sizeof entrada, stdin) == NULL)
            return 0;

        // Descarta uma linha que ultrapassou o buffer.
        if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            printf("Entrada muito longa.\n");
            continue;
        }

        char *fim;
        errno = 0;
        long opcao = strtol(entrada, &fim, 10);

        if (fim == entrada || errno == ERANGE) {
            printf("Digite um numero de 0 a 4.\n");
            continue;
        }

        while (isspace((unsigned char)*fim))
            fim++;

        if (*fim != '\0' || opcao < 0 || opcao > 4) {
            printf("Opcao invalida.\n");
            continue;
        }

        return (int)opcao;
    }
}
